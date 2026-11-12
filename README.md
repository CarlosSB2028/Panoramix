# Panoramix

Multithreaded C program simulating a Gaulish village: several villagers drink magic potion from a shared pot while a single druid refills it when it is empty. Epitech project (2nd year, system programming: POSIX threads, mutexes and semaphores), written **solo** in C between 28 April and 11 May 2025.

> Epitech students: this repository is a portfolio piece. Do not copy it for your own submission.

## What it does

```
./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_refills>
```

- Each villager is a thread. It drinks one serving (if the pot is not empty), fights, and repeats until its `nb_fights` are used up.
- When a villager finds the pot empty, it wakes the druid and waits for the refill.
- The druid is a thread that sleeps until woken, refills the pot (`pot_size` servings), and can do so at most `nb_refills` times, after which he goes back to sleep for good.
- Invalid arguments exit with code 84 and a usage message.

Synchronisation: one mutex protecting the pot, plus two semaphores (`druid_sem` to wake the druid, `pot_full_sem` to wake waiting villagers).

## Assignment (summary)

Simulate, in C, a village where villagers drink magic potion from a shared pot refilled by a druid (`./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_refills>`, all values > 0, otherwise usage and exit 84). Each villager and the druid run in their own thread; the pot starts full; a villager takes a serving before each fight, wakes the druid when the pot is empty and waits for the refill; the druid refills at most `nb_refills` times, then stops; the program ends when all villagers are done. Mutexes and semaphores are mandatory and the exact messages (`Villager <id>: Going into battle!`, `Druid: I'm ready... but sleepy...`, etc.) are specified.

Compared with the code: this matches the README above (one mutex, two semaphores, messages as specified, exit 84 on invalid arguments).

## Build and run

```bash
make
./panoramix 3 5 3 2
```

Example output (shortened):

```
Druid: I'm ready... but sleepy...
Villager 1: I need a drink... I see 0 servings left.
Villager 1: Hey Pano wake up! We need more potion.
Druid: Ah! Yes, yes, I'm awake! Working on it! Beware I can only make 1 more refills after this one.
Villager 1: Take that roman scum! Only 0 left.
...
Druid: I'm out of viscum. I'm going back to... zZz
```

## Tests

```bash
tests/run_tests.sh        # optional argument: number of repeated runs (default 100)
```

It builds the project, checks the argument handling (exit code 84), a valid run, and repeats a run 100 times with a 5 s timeout to detect deadlocks. Result on Linux/GCC 13: all checks pass, 100/100 runs terminate (the test script is a later addition, not part of the original submission).

## Known limitations

The code is published exactly as submitted. Observed on re-testing:

- **Data race**: `servings_left--` in `villager_drink` (`src/villager.c`) is done after the mutex is released. ThreadSanitizer reports it (`gcc -fsanitize=thread`). In practice the program has never deadlocked or crashed in my runs, but the serving counter is not strictly protected.
- `nb_villagers` is decremented in `villager_stop` without locking, which is also racy in theory.
- Villagers still having fights when the druid has no refills left stop early; this follows the subject's behaviour but means total fights are not always consumed.
- Epitech coding-style checks were run in school CI (its workflow was removed from this public copy).

## Layout

```
main.c            argument parsing, initialisation, thread creation
src/druid.c       druid thread
src/villager.c    villager threads
include/          shared structures
tests/            run_tests.sh
```
