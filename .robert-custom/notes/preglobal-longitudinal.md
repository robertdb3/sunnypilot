# openpilot longitudinal on a preglobal Subaru: why it is off, and what it would take

`openpilotLongitudinalControl` is false on this 2018 Outback. EyeSight owns throttle and braking;
sunnypilot only steers. Nearly every longitudinal frustration in
[`device-journey-runbook.md`](device-journey-runbook.md) descends from that one fact — ICBM exists
only because openpilot cannot command speed directly (symptom 4), the SCC-V/SCC-M tags do nothing
because the planner has no throttle to move (symptom 8), and the fine-step attempt that crash-looped
`card` was an attempt to press buttons more precisely (symptom 10).

This note records why it is disabled, and what changing it would actually involve.

**The headline, because it is not what I expected going in:**

> The preglobal platform carries a **complete longitudinal command surface**, structurally identical
> to the global platform that openpilot longitudinal already drives. It is disabled by policy and by
> missing safety code — not by missing hardware capability.

That is a statement about *feasibility*, not about advisability. Read §6 before getting excited.

---

## 1. The capability exists

Preglobal EyeSight commands the car through three messages. Global uses the same three, one address
block higher, with the same signal semantics:

| Role | Preglobal | Global | Key signals |
|---|---|---|---|
| Brake | `ES_Brake` **0x160** | 0x220 | `Brake_Pressure` (16-bit), `Cruise_Brake_Active`, `Cruise_Activated`, `Cruise_Brake_Lights` |
| Throttle | `ES_Distance` **0x161** | 0x221 | `Cruise_Throttle` (13-bit, see §10), `Car_Follow`, `Close_Distance`, `Standstill`, `Cruise_Button` |
| RPM | `ES_Status` **0x162** | 0x222 | `Cruise_RPM` (16-bit), `Cruise_Activated`, `Brake` |

Source: `opendbc/dbc/generator/subaru/_subaru_preglobal_2015.dbc`. The 2018 Outback resolves to
`subaru_outback_2019_generated`, which `IMPORT`s that file.

openpilot's global longitudinal drives precisely `Cruise_Throttle`, `Cruise_RPM` and
`Brake_Pressure`. Every signal it needs exists here under the same name.

## 2. It is switched off in four independent places

Each is a real gate. Removing any one alone accomplishes nothing.

**(a) The availability flag.** `opendbc/car/subaru/interface.py:90`:

```python
ret.alphaLongitudinalAvailable = not (ret.flags & (SubaruFlags.GLOBAL_GEN2 | SubaruFlags.PREGLOBAL |
                                                   SubaruFlags.LKAS_ANGLE | SubaruFlags.HYBRID))
ret.openpilotLongitudinalControl = alpha_long and ret.alphaLongitudinalAvailable
```

`PREGLOBAL` is excluded, so no toggle anywhere in the UI can make this true.

**(b) The controller throws the values away.** `carcontroller.py:65-77` computes
`cruise_throttle`, `cruise_rpm` and `cruise_brake` from `actuators.accel` **unconditionally** — that
code runs on your car today. Then the preglobal branch at line 97 sends only:

```python
can_sends.append(subarucan.create_preglobal_es_distance(self.packer, cruise_button, CS.es_distance_msg))
```

`create_preglobal_es_distance` copies every signal verbatim from the camera's message, overrides
`Cruise_Button`, and recomputes the checksum. `Cruise_Throttle` is passed straight through, so the
computed longitudinal values are simply discarded. The global branch below (lines 102-117) hands
them to `create_es_status` and `create_es_brake`. **The plumbing is already there and already runs;
preglobal just has nothing consuming it.**

**(c) Panda would reject the transmission.** `opendbc/safety/modes/subaru_preglobal.h` permits only
two TX messages:

```c
#define SUBARU_PG_COMMON_TX_MSGS \
  {MSG_SUBARU_PG_ES_Distance, SUBARU_PG_MAIN_BUS, 8, .check_relay = true}, \
  {MSG_SUBARU_PG_ES_LKAS,     SUBARU_PG_MAIN_BUS, 8, .check_relay = true},
```

`ES_Brake` (0x160) is not in the list, so panda blocks it. The preglobal `tx_hook` checks **steering
only** — no accel limits, no brake checks — and `subaru_preglobal_init` never reads
`SUBARU_PARAM_LONGITUDINAL`, so the `SubaruSafetyFlags.LONG` bit that `interface.py:98` would set is
simply ignored here.

**(d) CarState never parses the messages.** `carstate.py` captures `es_brake_msg` and
`es_status_msg` only inside `if not (self.CP.flags & SubaruFlags.PREGLOBAL)`. Preglobal reads
`ES_Distance` (for `Cruise_Button` and `Cruise_Fault`) and nothing else longitudinal.

## 3. The relay, and why bus 2 is the interesting one

`check_relay = true` does not mean "check something". In `safety_fwd_hook`, a TX entry with
`check_relay` **statically blocks** the camera's copy of that message from being forwarded, so
openpilot's version is the only one the car ever sees. That is why ICBM works at all: the ACC ECU
receives `Cruise_Button` solely because the carcontroller echoes it.

Consequently, right now:

- `ES_Distance` — camera's copy **blocked**; openpilot rebuilds it (copying `Cruise_Throttle`
  through unchanged) and adds the button.
- `ES_LKAS` — camera's copy **blocked**; openpilot steers.
- `ES_Brake`, `ES_Status`, `ES_DashStatus`, `ES_LDW` — **forwarded untouched** from EyeSight.

This gives a free observation point. On **bus 2** you can watch what EyeSight *wants* to command
while it is genuinely driving the car; on **bus 0** you see what arrives. That is ground truth for
the scaling, obtainable with zero risk, and it is what
[`tools/log_es_longitudinal.py`](../tools/log_es_longitudinal.py) captures.

### A note on where the DBC comes from

No `*_generated.dbc` is committed — `opendbc/dbc/*_generated.dbc` is gitignored, and the prebuilt
device skips the build step entirely (`launch_chffrplus.sh:91`). The files are nonetheless
unnecessary: `opendbc/can/dbc.py` resolves a name through `get_generated_dbcs()`, which lazily
builds every generated DBC **in memory** on first use. So `CANParser("subaru_outback_2019_generated",
...)` works on the device with no file on disk. This is why the probe tool can construct parsers by
exactly the same route `carstate.py` does, and one more reason it only runs on the device.

## 4. What a real implementation would require

Not a sketch — this is the actual checklist, in dependency order.

1. **Measure the scaling** (§5). Everything below depends on numbers nobody has.
2. **Safety limits and TX checks** in `subaru_preglobal.h`: add `ES_Brake` (and likely `ES_Status`)
   to the TX list with `check_relay = true`; define a preglobal `LongitudinalLimits`; call
   `longitudinal_brake_checks` / `longitudinal_gas_checks` / `longitudinal_transmission_rpm_checks`
   in the tx hook; read a `SUBARU_PARAM_LONGITUDINAL` flag in `init`.
3. **Safety tests.** `opendbc/safety/tests/test_subaru_preglobal.py` already exists and would need
   the longitudinal cases. This is a coverage obligation, not a formality — it is the file that
   proves the panda cannot be made to command an unbounded brake.
4. **Custom panda firmware.** Safety code compiles *into* the panda. See §6.
5. **CAN construction**: `create_preglobal_es_brake`, `create_preglobal_es_status`, and extending
   `create_preglobal_es_distance` to override `Cruise_Throttle` instead of copying it. Checksums are
   already solved — `subaru_preglobal_checksum` exists.
6. **CarState**: parse `ES_Brake` / `ES_Status` on the preglobal path.
7. **Interface**: flip availability. Note sunnypilot already overrides comma's preglobal restriction
   in `_get_params_sp` (`interface.py:105` un-sets `dashcamOnly`, which is the only reason this car
   drives at all under sunnypilot) — so that hook is the designed place for a fork to do this,
   rather than patching comma's `_get_params`.
8. **Tuning**: re-derive the accel→signal lookups from §5's measurements.
9. **Staged bring-up** on the car, offroad first.

## 5. The tuning-constant problem

`CarControllerParams` ships these, and they are all derived from **global** cars:

| Constant | Value | Meaning |
|---|---|---|
| `THROTTLE_MIN` / `THROTTLE_MAX` | 808 / 3400 | approx 2 m/s² at max |
| `THROTTLE_INACTIVE` | 1818 | "zero acceleration" |
| `THROTTLE_ENGINE_BRAKE` | 808 | what EyeSight sets while braking |
| `RPM_MIN` / `RPM_INACTIVE` / `RPM_MAX` | 0 / 600 / 3600 | |
| `BRAKE_MIN` / `BRAKE_MAX` | 0 / 600 | "about -3.5 m/s² from testing" |

Whether any of these transfer to preglobal is **unmeasured**. `Cruise_Throttle` is 12-bit on both
platforms, which is suggestive. `Brake_Pressure` is less reassuring: preglobal declares it 16-bit
with a stated range of `[0|255]`, while global declares the same signal 16-bit with `[0|65535]`.
DBC min/max are advisory metadata — the parser does not clamp to them — so this is not a functional
contradiction, but it does mean preglobal's stated maximum is almost certainly an unverified
placeholder from whoever reverse-engineered the message. The usable range is genuinely unknown.

Adopting global's numbers unverified would be the same mistake as symptom 14, one tier more
dangerous: there, an untested assumption crashed the UI; here it would command the brakes.

### Measured, 2026-08-18

Four routes off the device: one highway (`0000000b`, 22 segments) and three with real braking and
stops (`00000011` firmest braking at −2.98 m/s², `0000000d` city with 9 stops in 9 segments,
`00000001` 40 segments with 22 stops). Roughly 28,000 samples, read off bus 2 — what EyeSight
actually commanded.

**Braking: global's constant roughly transfers.** With standstill excluded, the relationship is
monotonic and consistent across all three braking routes:

| `Brake_Pressure` | n | median `aEgo` |
|---|---|---|
| 0–49 | 991 | −0.30 |
| 100–149 | 168 | −0.98 |
| 200–249 | 97 | −1.58 |
| 300–349 | 18 | −1.99 |
| 450–499 | 17 | −2.76 |

Linear fit **`aEgo = −0.00519 × pressure − 0.246`**. So −3.5 m/s² needs about **627** counts, and
global's `BRAKE_MAX = 600` yields **−3.36 m/s²**. Within ~5% — **this constant is close enough to
transfer**, which is worth knowing precisely because the throttle constants are not.

**Throttle: `THROTTLE_INACTIVE` is not a constant here.** Steady-state throttle rises with speed, as
drag would predict:

| `v_ego` (m/s) | n | median `Cruise_Throttle` |
|---|---|---|
| 10–14 | 537 | 2151 |
| 15–19 | 708 | 2135 |
| 20–24 | 619 | 2484 |
| 25–29 | 1081 | 2687 |
| 30–34 | 261 | 2698 |

Global ships a single `THROTTLE_INACTIVE = 1818`, which is **below the entire observed range**. A
port using it would command a large spurious deceleration at every speed. Observed `Cruise_Throttle`
spans **2 – 4063**, against global's 808 – 3400: both ends are wrong, and the top is near the 12-bit
ceiling of 4095.

> **Corrected 2026-12-29:** `Cruise_Throttle` is 13 bits wide, not 12. Values above 4095 wrapped round to small
> ones, so this range and the table's top rows are too low. The real range is 808 – 4545 (see §10).

**`Cruise_RPM` spans 100 – 3408.** An earlier highway-only reading suggested a floor of 1414; city
data disproves that. Global's `RPM_MIN = 0` / `RPM_INACTIVE = 600` is not obviously wrong, but what
this signal *means* on preglobal is still unestablished.

**Standstill hold: median 294 counts, max 311** (n=571). EyeSight applies real brake pressure to hold
the car stopped. This is a distinct operating mode from deceleration and any implementation has to
model it separately.

### Two methodological traps, both caught only by real data

**1. Bus 0 carries nothing.** The first run compared bus 2 against bus 0 and produced a
plausible-looking result. On the `can` service, frames placed on the main bus are reported with the
TX-echo flag — `src = 0 | 0x80 = 128` — and bus 0 itself is empty. Parsing it returns zeros forever,
which imitates a *clean* comparison exactly when the true signal is also zero: `ES_Brake` looked
99.1% consistent while nothing was being compared at all. Verified by counting addresses per bus:

```text
service   message       bus    frames
can       ES_Brake        2      1200
can       ES_Brake      128      1200
sendcan   ES_Distance     0      1196
```

**2. Standstill destroys the brake curve.** EyeSight holds ~294 counts at a stop with `aEgo = 0`.
Including those samples dragged whole buckets to a median of 0.00 — route `0000000d` had 320 of them
in the 250–299 bucket alone — making the curve look non-monotonic and unusable. Excluding standstill
and driver braking is what turned it into the clean fit above. Both the tool and this note now do so.

### Confirmed while measuring

- **`ES_Brake` is a bit-identical hardware forward** — 0 mismatches in 8,934 samples. openpilot never
  touches it today, exactly as §3 predicted.
- **openpilot's `ES_Distance` trails the camera by up to 5 frames.** 39% of samples differ
  instantaneously, but at full rate **99.8% resolve to a camera value within ±5 frames** and none
  were zero — the carcontroller's `if self.frame % 5 == 0` cadence, not a lossy rebuild.

### What is now known, and what is not

Known: the brake scale (and that global's is usable), the throttle range and its speed dependence,
the standstill hold, and that the forwarding model behaves exactly as the code says.

Not known: what `Cruise_RPM` actually does on preglobal; how the car responds to *commanded* rather
than observed values — every number here is EyeSight driving, and nothing proves the ECU accepts the
same values from openpilot; and whether EyeSight faults when its own `ES_Brake` is replaced. Those
need transmission, which needs the safety work in §6.

## 6. The safety line — tradeoffs, no decision

Longitudinal control cannot be done without changing panda safety code. That has three consequences
worth stating plainly, so the decision is made with them in view rather than around them.

**This fork forbids it today, deliberately.** `verify_candidate.py` `PROTECTED_PREFIXES` blocks
`opendbc_repo/opendbc/safety/` and `panda/` outright, and the build fails on any change there. That
rule is why every patch so far has been in the "userspace mistakes are recoverable" tier (trap 14),
and it is the reason a bad patch has so far only ever cost a stuck UI rather than a control event.

**The firmware is prebuilt and signed.** `panda/board/obj/*.bin.signed` ships in the staging branch.
Safety code is compiled into it, so a change means building and flashing custom panda firmware, and
the device would then be running non-stock safety code. The rollback story gets materially worse:
today a bad candidate is fixed by reverting a Python patch, as on 2026-08-18. With custom safety
firmware, recovery may mean reflashing the panda — potentially in a car that will not drive.

**The test obligation is real.** opendbc's safety suite is not a formality; it is the mechanism by
which "the panda will refuse an unsafe command" is a fact rather than a hope. Anything less than
full coverage for the new limits is not a shortcut, it is removing the backstop.

Against that: the work is *bounded and well-understood*. The global implementation is a working
template, the message surface is identical, and the failure modes are the ones opendbc's limits
framework was built to constrain.

No recommendation is recorded here on purpose. (The decision, when it came, is §9.)

## 7. Prior art, and why it is still undone

- **comma deprecated the platform.** Preglobal is `dashcamOnly` upstream (`interface.py:21`) — comma
  ships support but refuses to engage. sunnypilot un-sets that flag, which is why the car drives.
  Upstream has no appetite for preglobal longitudinal.
- **A funded bounty went unclaimed.** A [GoFundMe for pre-global Subaru openpilot longitudinal
  support](https://www.gofundme.com/f/preglobal-subaru-openpilot-longitudinal-support) raised
  **$2,550** against a $1,700 goal from 11 donors (Aug 2023), for a working upstream PR with two
  user confirmations. Three years on, the code still excludes preglobal. Strong evidence of effort
  required — not of impossibility.
- **The only real POC was global.**
  [PR #25345](https://github.com/commaai/openpilot/pull/25345) implemented Subaru longitudinal by
  rewriting `cruise_throttle` / `cruise_rpm` and a linear brake signal, tested on a **2018 Crosstrek**
  (a global car), and was closed as superseded. It also hit an instructive bug: a large multi-bit
  signal was mis-split and caused EyeSight faults — a reminder that these messages are checksummed,
  counted, and watched by an ECU that will fault if it dislikes what it sees.
- **sunnypilot's existing preglobal longitudinal work takes the opposite approach.**
  `opendbc/sunnypilot/car/subaru/stop_and_go.py` achieves stop-and-go by **deceiving** EyeSight —
  spoofing `Throttle` (0x140) and `Brake_Pedal` (0xD1) onto the *camera* bus so EyeSight believes
  conditions warrant a resume. Panda permits exactly those two extra TX messages under
  `SUBARU_PG_STOP_AND_GO_TX_MSGS`. It is worth understanding as a precedent: influence EyeSight
  rather than replace it, at a fraction of the risk. Whether more of the longitudinal goal can be
  reached that way is an open and much cheaper question than §4.

## 8. Next step

Measure before deciding anything. On the device, against drives that already happened — **no new
driving, nothing transmitted**:

```bash
PYTHONPATH=/data/openpilot /usr/local/venv/bin/python /tmp/log_es_longitudinal.py \
    --route-glob '/data/media/0/realdata/<route>--*/rlog.zst' --csv /tmp/es.csv
```

The tool must run **on the device**: its route path imports `openpilot.selfdrive.pandad`, whose
compiled extension is aarch64-Linux, so it cannot be exercised on a laptop or an x86 CI runner —
the same barrier documented in symptom 14. Copy it over with `scp` first; `.robert-custom/` is
maintenance-repo only and is not part of the installed tree.

It prints measured ranges beside the global constants, the real brake-pressure→deceleration mapping,
and a bus-2-versus-bus-0 consistency check. Those numbers turn §5 from a blank into a decision.

## 9. Decision and implementation (2026-10-21): blended, not replaced (RETIRED)

> **Retired on this branch.** In the car, EyeSight faulted 0.54 s after the brakes reported cruise braking it had
> not asked for, and stayed faulted until the ignition was off. §10 replaces it.

The owner chose to build it, in a form that sidesteps §6's worst tradeoff. openpilot does not replace
EyeSight; it **blends** with it. Each EyeSight message is rebuilt as it arrives, and openpilot may only
add braking (`max(EyeSight, openpilot)`) or remove throttle (`min(EyeSight, openpilot)`). `Cruise_RPM`
passes through. EyeSight's ACC, and its AEB, stay underneath as a floor. With cruise off, or openpilot
disengaged, the car receives EyeSight's bytes exactly. Patch `0020`; runbook entry 18.

**Measured before building (41 min of the 2026-10-18 drives, grade removed using `orientationNED`):**
`Brake_Pressure` explains deceleration with r = 0.83 at a 0.25 s lag. Beyond coasting it is near linear,
about −0.0055 m/s² per count (§5's −0.00519 fit agrees). `Cruise_Throttle` has r = 0.74 at 0.4 s and
depends on speed; `Cruise_RPM` has r = 0.22. EyeSight's flags follow fixed rules: `Cruise_Brake_Active` and
`ES_Status.Brake` equal `Brake_Pressure > 0` in every sample. Its brake lights lag its braking by about
1.3 s, so braking that openpilot adds turns them on at ≥70 and off below 20. Checksums use byte 7, except
`ES_Status`, which uses byte 4. All 64,856 logged camera messages decode and re-encode byte-exact.
Scripts and data: branch `research/preglobal-long`.

**Safety (`subaru_preglobal.h`, param bit 2).** `ES_Brake` and `ES_Status` are intercepted (`check_relay`),
and the three camera messages are rx-checked at 20 Hz on bus 2. Each transmitted value must fall within
EyeSight's last three requests (150 ms, covering the rebuild delay). There are two exceptions:
`get_longitudinal_allowed()` lets braking rise to `SUBARU_PG_MAX_BRAKE` (600), and lets throttle fall to
808. EyeSight braking beyond 600 passes through. Without the bit, nothing changes. Obligations met: the
full suite (8,646 tests), 100% line coverage, and MISRA, each verified against a deliberately broken
control. Twenty-one hand-made mutations of the new safety logic are all caught by the tests.

**Firmware.** The shipped panda image is signed with the public debug key, and the car's bootstub
accepts it. Rebuilding it from upstream's sources with upstream's pinned toolchain reproduces it byte for
byte. `build_panda_firmware.sh` requires that reproduction before it builds ours, so our image differs
from upstream's only by our source change.

**Residual risks, stated plainly:**
- If `card` dies while `pandad` lives, the relay keeps blocking the camera's `ES_Brake`, so the car stops
  receiving EyeSight's braking messages until `pandad` stops heartbeating (about 5 s, then SILENT and the
  relay opens). This is the same exposure the stock preglobal port already has for `ES_Distance` and
  `ES_LKAS`, and that upstream global longitudinal has for `ES_Brake`.
- Whether EyeSight cancels cruise when openpilot slows the car with no lead ahead is unmeasured. No
  logged drive had cruise engaged below 11 mph without a lead.
- How the ECUs react to commanded rather than observed values is unproven until the car drives it.

**Why not the openpilot simulator:** it emulates a 2022 Civic on Honda CAN, so none of this code would
run. The tests replay the car's own logs through the real `CarInterface` and the compiled safety code:
toggle off is byte-identical to the previous code for 47,814 cycles, and pass-through is byte-exact for
every camera message. Engaged, with openpilot's logged plan as the request, there are 0 rule violations
and 0 panda rejections.

## 10. Full longitudinal on a test branch (2026-12-29)

Patch `0020` on branch `outback-long-test` is sunnypilot/opendbc PR #624 at `b4c734d6` (jubilant-slips, tested
by its author on a 2019 Outback 2.5i), fitted around `0001`, `0004` and `0008`. **Not merged to `master`, so the
daily build never picks it up. Not driven on this car.**

**How it differs from §9.** openpilot sends its own throttle, RPM and brake instead of trimming EyeSight's. The
fault is avoided by what the camera is told: it gets copies of `Brake_Type` and `Throttle` in which
`Brake_Cruise_On` repeats the camera's own brake request, so it sees the reply it expects. The driver's pedals in
those copies must match what the car really sent, and the panda enforces that. The one exception is a small gas
tap below 2 m/s that releases the camera's standstill hold.

**AEB.** When the camera starts a collision warning or AEB, the panda blocks openpilot's three messages and
forwards the camera's until the event ends. openpilot can't claim AEB itself. The safety tests replay the author's
logged events. None were recorded on this car.

**Limits in the panda:** throttle 808 up to a speed-dependent ceiling (under 2 m/s² for every tuned engine), brake
0 – 600, RPM 0 – 3600. The camera's top throttle bits must read 1; the author saw 2 command full throttle.

**This car's engine (firmware `b5 22 40 70 07`)** needs its own table; without one, the toggle is unavailable.
Fit to stock ACC on five drives and checked on three others: typical throttle miss 218 against 326 with the PR's
engine table, RPM 127 against 323. Final numbers use all eight.
- It holds speed with 200 – 400 more throttle than the PR's engine above 30 mph.
- Throttle at or below about 1818 is fully shut. The PR draws one line from holding speed down to 808, which here
  would slow the car nearly twice as hard as asked for small requests. `throttle_shut` stops the line at 1818.
- openpilot's pitch reads 0.2 – 0.6 deg nose down on every drive. The tables include that offset on purpose.
- **Below about 30 mph this car has almost no data** (0.7 minutes moving under 20 mph). Low-speed throttle, pulling
  away and the final stop are the PR's numbers.

**Checked on 33 recorded minutes, through the real `CarInterface` and the compiled safety code:**
- Toggle off: byte-identical to the published build, 138,608 messages.
- Toggle on: 118,812 throttle, RPM and brake messages. One of each was refused, on the frame where cruise switched
  off with the camera still braking. All 296,959 copies to the camera were in order, changed only in the
  acknowledgement, brake lamp, gas tap and parity bits.
- Asked for the acceleration the car really had, throttle is within about 170 of EyeSight's on average above 11 mph,
  and braking is close to EyeSight's.

This is open loop. It can't show how the car, or EyeSight, reacts to being driven this way.

**Residual risks:**
- If the comma loses power or crashes with cruise on, the camera takes over from a state it was misled about and can
  accelerate hard. The author reports this. Be ready to brake.
- EyeSight believes its own brake requests are being met. If it faults, AEB is off until the ignition is cycled.
- No radar: following distance comes from the camera model alone.

## Related

- [`device-journey-runbook.md`](device-journey-runbook.md) — symptoms 4, 8, 9, 10 are all
  consequences of longitudinal being unavailable
- [`architecture-orientation.md`](architecture-orientation.md) §5 — why this car is the awkward case
- [`decoupled-toggle.md`](decoupled-toggle.md) — the *lateral* equivalent of this question, and the
  same safety-tier conclusion
