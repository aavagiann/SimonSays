# SimonSays

A desktop memory sequence game built with **C++** and **Qt Widgets**. The player watches a sequence of highlighted colored buttons and repeats the exact order while tracking the current step and best record.

## Features

* **Sequence Generation & Playback:** Generates random step sequences and highlights buttons sequentially with timed visual feedback.
* **Input Validation & Progression:** Checks each player click in order, advances to the next round on completion, and resets cleanly on a new game.
* **Score & Record Tracking:** Displays the active step count and persists the highest achieved score during the session.

## Tech Stack

* **Language:** C++
* **Framework:** Qt (Widgets, Timers, Layouts, Signals & Slots)

## Build & Run

1. Open the project in **Qt Creator** (using `SimonSays.pro`).
2. Configure a valid Qt kit for your platform.
3. Build and run the application.