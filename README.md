# Cone Time

## General Usage

A productivity tool to help you have excellent quality time.
Focus for 30 minutes, then take a 5-minute or 10-minute break.

| Key | When | Action |
|---|---|---|
| `Enter` | menu | start focus |
| `B` / `L` | menu or focus | short / long break |
| `R` | focus | restart the focus timer |
| `R` | break | skip the break |
| `C` | after a break during focus | continue focus |
| `Q` | menu, timer or prompt | quit |

Completed focus sessions and breaks are saved to CSV files.

## Build (Windows, MSYS2 UCRT64)

```powershell
cmake --preset ucrt64
cmake --build --preset ucrt64
.\apps\conetime.exe
```

## Roadmap

- [x] Core timer for Cone Time
- [x] Focus, short break and long break
- [x] Track usage each day
- [ ] Show time as `MM:SS`
- [ ] Show focus and break minutes per day
- [ ] Draw a window on Windows (Win32)
- [ ] Limit notifications and distracting apps during focus
- [ ] Handle the CSV file check/write race
