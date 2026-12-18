# INFO2 display application

Branch `feature/info2-cleanup` cleans this application into display/demo firmware for the
1991 Firebird. The frozen Base-4Inch repository is unchanged. STATUS.md records
source evidence, verification limits and the VS Code handoff.

## Demo behavior

GAUGE_DEMO_MODE=1 preserves 30-second up/down sweeps of fuel 0 to 100 percent and battery 11 to 15 V,
including the existing independent fractional needle and rounded digit updates.

All existing visuals and the LVGL FPS/CPU overlay are retained. Display setup
keeps the validated 720 x 720 board configuration, two DMA partial buffers,
DSI clock compatibility wrapper with both link flags and 50 percent brightness.
No direct CAN, ADC/tach acquisition, GPS, UART forwarding, lap timing or local
mileage persistence starts. Demo values never update production history.
Live Gateway input is deliberately unimplemented; setting demo mode to zero
fails compilation rather than restoring old sensor code.

## Build and check

Use the existing ESP-IDF 5.5.6 environment, esp32p4 target and board settings:

```
idf.py build
```

Preserve local SDK configuration, port selection, flash/partition settings and
dependencies. The DSI compatibility wrapper retains the IDF 5.5.6 P4 revision
3.x clock correction. No dependency upgrade or retargeting is part of cleanup.
Firmware build and on-device visual/performance validation remain pending.
After authorized flashing, compare both styling and timing with main and record
FPS/CPU readings and any visual regression in STATUS.md.

## Host regression test

```
python tests/run_host_tests.py
```

Requires a host C compiler (CC, default cc). Tests compare the real old/new demo
callbacks using fake BSP/LVGL at 12001 sequential 10 ms ticks. This validates
value sequences and startup parameters, not rendered pixels or ESP-IDF linkage.

## Future data integration

Vehicle acquisition and accounting belong to Gateway. A future display receiver
needs coordinated transport/payload definitions and stale-data handling; the old
multi-ECU auto-detector and sensor paths have been removed. No new outgoing
messages or simulator compatibility are claimed by this branch. Retained visual
assets include boot resources even if they are not active in the current demo.
