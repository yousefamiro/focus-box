# Focus Box

A small C++ console program for Windows that puts three everyday tools behind one numbered menu: a live clock, a Pomodoro-style countdown, and a random number generator. It is one file of standard C++ (about 120 lines) and needs nothing beyond the Windows headers.

## Features

| Option | What it does |
| --- | --- |
| 1. Show Time Counter | Asks for hours, minutes and seconds, then counts up one second at a time, rolling over at 60 seconds, 60 minutes and 24 hours. |
| 2. Pomodoro Timer | Asks for a focus duration, counts down one second at a time, and prints `Time Finished!` when it reaches zero. |
| 3. Random Number Generator | Asks for a range (`from to`) and prints one random integer inside it. If the range is entered backwards, the two ends are swapped. |
| 0. Exit | Prints `Goodbye` and closes the program. |

Any other input prints `Invalid choice!` and returns to the menu.

## Build and run

Windows only: the program uses `<windows.h>`, `Sleep()` and `system("cls")`.

With g++ (MinGW):

```
g++ yousef.cpp -o toolkit.exe
toolkit.exe
```

With Visual Studio (Developer Command Prompt):

```
cl yousef.cpp /EHsc /Fe:toolkit.exe
toolkit.exe
```

## How it is organised

- `Times(hours, min, sec)` — the count-up clock. Takes the three values by reference, reads them from the user, then loops forever redrawing the time once a second.
- `pomodoro(hours, min, sec)` — the countdown. Same signature; decrements the same three values and carries 60 seconds into a minute and 60 minutes into an hour.
- `RandomNumber(from, to)` — returns `rand() % (to - from + 1) + from`, after swapping the bounds when `from` is larger than `to`.
- `main()` — seeds `rand()`, then runs the menu loop: clear the screen, print the four options, read a choice and dispatch it with a `switch`.

## Known limitations

- Option 1 never returns to the menu; the only way out is closing the window.
- The countdown cannot be paused or cancelled once it starts.
- Input is not validated, so typing a letter leaves `cin` in a failed state and the menu misbehaves.
- `system("cls")` and `Sleep()` are Windows-only, so the code does not build on macOS or Linux as written.
