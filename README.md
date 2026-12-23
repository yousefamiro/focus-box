# Focus Box

Focus Box is a small C++ console program for Windows that puts three tools behind one numbered menu: a clock that counts up from a time you type, a Pomodoro-style countdown, and a random number generator. The whole program is one file, `yousef.cpp`, 117 lines, and it uses only the standard library plus `<windows.h>`. There are no classes, no header files and no saved data; everything happens on screen while the program is running.

## The main menu

`main()` clears the screen and prints a box with four choices:

```
===============================
1. Show Time Counter
2. Pomodoro Timer
3. Random Number Generator
0. Exit
===============================
Enter your choice:
```

It reads an integer with `cin >>` and hands it to a `switch`. Choice 1 calls `Times`, choice 2 calls `pomodoro`, choice 3 reads a range and calls `RandomNumber`, and choice 0 prints `Goodbye` and ends the program. Any other number prints `Invalid choice!`, waits one second and shows the menu again. The menu sits inside an endless loop, so after option 2 or 3 finishes the menu comes back. Option 1 is the exception: it never returns, so the menu does not come back after it.

## Show Time Counter (option 1)

This is a count-up clock. It asks for three numbers:

```
Hours: Minutes: Seconds:
```

Whatever you type becomes the starting time, and the program then counts up one second at a time and redraws the screen every second. When the seconds pass 59 they go back to 0 and the minutes go up by one; when the minutes pass 59 they go back to 0 and the hours go up by one; when the hours pass 23 they go back to 0. So it behaves like a clock face, not like a stopwatch that keeps growing past 24 hours.

The time is printed exactly as the numbers are, without leading zeros, so a time of 7 hours, 5 minutes and 3 seconds prints as `7:5:3`. The redraw is done with `system("cls")`, which is why the display looks like a single line that keeps updating instead of a growing list.

There is no key to stop it and no way back to the menu. The loop in `Times` has no exit condition, so the only way out of this option is to close the console window.

## Pomodoro Timer (option 2)

This is a countdown. It prints `Enter focus time:` and then asks for hours, minutes and seconds in the same way as option 1. It then counts down one second at a time, carrying backwards: when the seconds would go below 0 they become 59 and the minutes drop by one; when the minutes would go below 0 and there is at least one hour left, the minutes become 59 and the hours drop by one.

The check for the end happens at the top of the loop: if hours, minutes and seconds are all 0, it prints `Time Finished!`, waits two seconds and leaves the loop, which takes you back to the main menu. The screen is cleared and redrawn once per second while it runs.

A countdown started at `0:0:5` prints 0:0:5, 0:0:4, 0:0:3, 0:0:2, 0:0:1 and then `Time Finished!`. A countdown started at `1:0:0` prints 1:0:0, then 0:59:59, 0:59:58 and so on down to zero.

The timer cannot be paused, stopped or restarted from the keyboard, and it makes no sound when it finishes.

## Random Number Generator (option 3)

It asks for a range on one line:

```
Enter range (from to):
```

You type two integers separated by a space. It prints `Random Number is: ` followed by one integer inside the range, both ends included, waits two seconds and returns to the menu. If you type the range backwards, for example `100 1`, the two ends are swapped first, so you still get a number between 1 and 100.

The randomness comes from `rand()`, which is seeded once at the start of `main()` with `srand((unsigned)time(NULL))`.

## Exit (option 0)

It prints `Goodbye` and returns from `main`, which ends the program.

## The functions

### `void Times(int &hours, int &min, int &sec)`

Takes three integers by reference, which are the `hours`, `min` and `sec` declared in `main`. They are passed by reference so that the function works directly on the same three variables the rest of the program holds, and so nothing has to be copied or returned.

It prints the three prompts and reads the three starting values with `cin >>`. It then enters `while (true)`: clear the screen, print `hours:min:sec`, `Sleep(1000)`, then `sec++`. After the increment it applies three carry rules: `sec > 59` moves one into `min` and resets `sec` to 0; `min > 59` moves one into `hours` and resets `min` to 0; `hours > 23` resets `hours` to 0.

It returns nothing, and because the loop has no `break` it never returns at all. It is called only from case 1 of the menu switch.

### `void pomodoro(int &hours, int &min, int &sec)`

Takes the same three integers by reference and reuses the same variables as `Times`. In practice only one of the two ever runs in a single run of the program, because `Times` never gives control back.

It prints `Enter focus time:` and reads hours, minutes and seconds. The loop then does this on every pass: clear the screen; if all three values are 0, print `Time Finished!`, sleep two seconds and `break`; otherwise print the time, sleep one second and `sec--`. After the decrement, `sec < 0` moves one minute down and sets `sec` to 59, and `min < 0 && hours > 0` moves one hour down and sets `min` to 59. There is a final `if (hours < 0) break;` which in normal use never fires.

It returns nothing. When it reaches zero it returns to `main`, and the menu loop starts again.

### `int RandomNumber(int from, int to)`

Takes the two ends of the range by value. If `from` is bigger than `to` it calls `swap(from, to)` first, so the function always works with the smaller number in `from`.

It returns `rand() % (to - from + 1) + from`, which is one integer between `from` and `to`, both included. It does not read anything from the user and does not print anything; the printing is done by the caller.

It is called once from case 3, with the two numbers the user typed.

### `int main()`

Seeds the random generator with `srand((unsigned)time(NULL))`, declares `hours`, `min`, `sec` and `choose`, and then runs the menu loop: clear the screen, print the four options, read `choose`, and dispatch with a `switch`.

Case 1 calls `Times(hours, min, sec)`, case 2 calls `pomodoro(hours, min, sec)`, and case 3 declares its own `from` and `to`, reads them, calls `RandomNumber(from, to)`, prints the result and sleeps two seconds. Case 0 prints `Goodbye` and returns 0. The `default` branch prints `Invalid choice!` and sleeps one second.

It returns 0 only through case 0. Every other path loops.

## How the pieces fit

`main()` owns the three time variables and the menu. It hands the time variables to `Times` and `pomodoro` by reference, so neither function needs a return value. `RandomNumber` is self-contained: it takes two numbers and returns one, and `main` does the printing. The only state in the program is those three integers and the `choose` variable, plus the random seed set once at startup.

## Build and run

The program is Windows only, because it includes `<windows.h>` and uses `Sleep()` and `system("cls")`.

With g++ (MinGW or MSYS2) on Windows:

```
g++ yousef.cpp -o focus-box.exe
focus-box.exe
```

With the Visual Studio Developer Command Prompt:

```
cl yousef.cpp /EHsc /Fe:focus-box.exe
focus-box.exe
```

Nothing else is needed: no libraries, no data files, no configuration.

## Known limitations

- Option 1 never returns. The loop inside `Times` has no exit, so once the counter starts you have to close the window to get out.
- The countdown cannot be paused, cancelled or restarted from the keyboard.
- There is no input validation anywhere. Typing a letter where a number is expected puts `cin` into a failed state; `cin` then keeps failing, the menu prints again and again without reading anything, and the program has to be closed.
- Times are printed without leading zeros, so `7:5:3` instead of `07:05:03`.
- The clock wraps at 24 hours back to 0, so it shows a time of day rather than a total elapsed time.
- `RandomNumber` uses `rand() % range`, which is slightly biased for ranges that do not divide evenly into the generator's output range. It is fine for a toy, not for anything that needs a fair draw.
- `swap()` is used in `RandomNumber` but `<utility>` is not included. It compiles because another header brings it in, but the include is missing.
- `system("cls")` and `Sleep()` mean the file does not build on Linux or macOS as written.
- There is no way to keep the time between runs; every option starts by asking for its input again.
