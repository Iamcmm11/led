# Architecture

Current stage status:
- `Stage A`: directory scaffold is ready.
- `Stage B`: layered CMake graph is active (`module -> managers -> application`).
- `Stage C`: task-oriented folders are enabled in each layer.
- `Stage D`: runtime entry uses layered task implementation from `User/app_main.cpp`.

Implemented task slice:
- `modules/system_monitor/`: low-level runtime snapshot probe (heap/task/stack watermark).
- `managers/system_monitor/`: health policy and report aggregation.
- `application/system_monitor/`: monitor thread, LED heartbeat, periodic status logging.
