# INFO2 development

This is the INFO2 application repository for the 91 Firebird display project.
Development is authorized here; the frozen baseline is Avenger454/Base-4Inch.
Preserve the validated 720 x 720 display initialization, DSI compatibility wrapper and linker flags.
Do not modify Base-4Inch as part of gauge development.
Keep demo distances separate from persistent mileage.

## Default sweep style for future gauge designs

- Use a narrow, opaque bright red (#FF0000) radial needle spanning the space between the inner and outer blue arcs.
- Default width is 7 px on a 720 x 720 face; scale proportionally on other displays.
- Calibrate needle endpoints to each face's arcs and its angle mapping to the scale; do not reuse another face's radii blindly.
- Prefer this over a moving dash or animated filled arc unless the user requests another style.
- Preserve bounded old/new needle invalidation, local point coordinates, unchanged-value skips, and static backgrounds.
- Keep the slow 30-second up/down demo sweep unless requested otherwise.

## Display-only cleanup and handoff

Read STATUS.md before work. Branch `feature/info2-cleanup` is display/demo only.
Keep GAUGE_DEMO_MODE=1 and preserve its existing visible values, sweep timing,
needle geometry, fonts/artwork, BSP/display setup and DSI wrapper/link flags.
Do not restore removed CAN autodetection, analog/GPS/tach acquisition, forwarding
or local mileage code. Gateway owns vehicle acquisition and accounting; live
receiver/control protocol needs separate coordination with Gateway and
DashControl_S3. Do not change Base-4Inch or another gauge in this repo's work.

Run python tests/run_host_tests.py for demo/startup changes and idf.py build in
the configured ESP-IDF environment. Host tests are not hardware validation.
Do not flash/start physical traffic without authorization. Keep simulated data
out of production history and preserve local VS Code settings and user edits.
Update STATUS.md after significant work with checks, omissions and next steps.
