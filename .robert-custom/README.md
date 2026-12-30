# custompilot maintenance assets

These files maintain the unofficial `robertdb3/sunnypilot` fork for a 2018 Subaru Outback
Preglobal on comma 3X.

## Branches

- `master` contains upstream sunnypilot plus this private-to-the-project maintenance machinery.
- `custompilot-staging` is generated from the latest installable upstream `staging` snapshot, then
  committed as a child of the current `custompilot-stable` tip so its promotion PR is mergeable.
- `custompilot-stable` is the only branch intended for installation on the comma.

The installation URL is:

```text
https://install.sunnypilot.ai/fork/robertdb3/custompilot-stable
```

`custompilot-stable` is never updated by the scheduled workflow. A passing candidate produces a
one-click GitHub comparison link. Promotion requires a human to review the upstream diff, open the
pull request, and merge it deliberately.

The updater pushes candidates with GitHub's workflow token. GitHub can mark the resulting PR event
as `action_required` instead of starting another workflow recursively. In that case, manually run
**Validate custom fork** on `custompilot-staging`; never bypass or remove the required `validate`
check. After promotion, an unchanged staging tip that is already an ancestor of stable is treated
as current so the daily updater does not create provenance-only churn.

## Automated update sequence

`.github/workflows/update-candidate.yml` runs daily and can also be started manually. It:

1. Fetches `sunnypilot/sunnypilot:staging`.
2. Requires the upstream `prebuilt` marker used by installable comma 3X snapshots.
3. Applies patches `0001`, `0002`, `0004`–`0006`, the narrow prebuilt Params compatibility port, then
   `0008`, `0017`, `0018`, `0020`, `0021`, `0022`, `0023`, `0024`, `0025`, `0026`, `0027`, `0028`, `0029` and `0030`, in the order `apply_candidate.sh` lists. (`0007`, `0009` and
   `0019` were retired once upstream or AGNOS did the same thing; the 3D scene, `0003`, `0010`, `0011`,
   `0015` and `0016`, is out of the build until it is ported to the software renderer. See symptoms 12
   and 19 in the runbook.)
4. Rejects patch conflicts and whitespace errors.
5. Rejects changes to driver monitoring, excessive-actuation checks, `opendbc/safety/`, panda,
   AGNOS, upstream license files, or stock cereal schemas. The one exception is openpilot
   longitudinal (`0020`). It may change the preglobal safety mode, the safety state structs in
   `declarations.h`, the RPM check in `longitudinal.h`, its tests, and the panda firmware built from
   them, and nothing else under those paths. `build_panda_firmware.sh` rebuilds that
   firmware only after reproducing upstream's shipped firmware byte for byte.
6. Runs the focused regression suite and compiles every changed Python file. When safety code
   changed, it also runs opendbc's full safety suite with 100% line coverage and MISRA
   (`check_safety.sh`), and rebuilds the firmware to prove it matches the safety code.
7. Records the exact upstream commit and customization digest in `CUSTOM_FORK_MANIFEST.json`.
8. Commits the validated candidate tree on top of the current stable tip; the manifest still
   records the exact upstream base used for construction and validation.
9. Publishes `custompilot-staging` and supplies a manual PR comparison link only when the upstream
   commit, customization stack, or candidate lineage actually changed.

Textual conflict freedom is not treated as proof of runtime compatibility. The runbook documents
real staging failures that merged cleanly but used incompatible cereal services, Cap'n Proto
fields, manager arguments, and prebuilt Params metadata. The PR remains a manual safety gate.

## Checking a candidate against your own drives

CI proves the stack builds and its tests pass. Before installing a rebase, these replay the car's
own recent drives through the candidate on a laptop, with no device involved. Build the candidate
tree natively (`uv sync`, `scons`), copy a few routes' rlogs and `/data/params/d` (skip
`CarParams*`, which carry the VIN, and anything secret), then run them with that tree's venv and
`PYTHONPATH=<tree>:<tree>/opendbc_repo`:

- `tools/replay_safety_route.py <routes dir> <route>`: whole route through the candidate's panda
  safety. Expect zero invalid rx and no redundancy fault. Rerun with the running build's tree on
  `PYTHONPATH` to tell a new blocked message from one that was already there.
- `tools/replay_drive_compare.py <route>--0/rlog.zst ... --car-params <dir>`: card, controlsd, and
  selfdrived in a closed loop with your settings, diffed against what the car did. Start at
  segment 0 (MADS only engages on the main-cruise press). Everything parsed from CAN should be
  bit-exact. Engagement, events, and alerts should match within a frame or two. Steering torque is
  where controller changes show up, so it is reported per speed band.
- `tools/check_param_upgrade.py <params dir> <rlog>`: the candidate's param migration on a copy of
  your settings, plus whether torqued keeps the learned Self-Tune cache.

## Contents

- `patches/`: ordered customization patches.
- `ports/`: compatibility code required by the pinned prebuilt layout.
- `tests/`: laptop/CI regression tests for the customized behavior.
- `automation/`: candidate construction, validation, notices, and workflow templates.
- `scripts/`: additional fork-compliance checks.
- `notes/device-journey-runbook.md`: authoritative history, rationale, traps, and recovery steps.
- `tools/`: parked diagnostics and visualization helpers.

## Licensing and status

This is an unofficial, public, open-source, personal, noncommercial fork. It is not affiliated
with or endorsed by comma.ai or SUNNYPILOT LLC.

This project uses software from Haibin Wen and SUNNYPILOT LLC and is licensed under a custom license requiring permission for use.

The upstream `LICENSE` and `LICENSE.md` must remain unchanged. See
`automation/CUSTOM_FORK_NOTICE.md` for the complete fork notice. Commercial, for-profit, or
closed-source use of sunnypilot-authored material requires permission from its author(s).

AI tools assisted with portions of the changes. Commit messages disclose that assistance, and the
maintainer remains responsible for understanding, reviewing, and testing every published change.
