# 🧮 C++ Console Math Quiz Game

A console-based arithmetic quiz application written in **C++**, built as a practical exercise in **Structured Programming**, modular decomposition, and state management. The program generates customizable math quizzes across multiple difficulty tiers and arithmetic operations, providing immediate round-by-round feedback and a final performance summary.

---

## 🎯 Core Features

- **Customizable Session Length:** Users choose the exact number of questions per quiz session.
- **Four Difficulty Levels:**
  - **Easy:** Random operands in the range `1 – 9`
  - **Medium:** Random operands in the range `10 – 99`
  - **Hard:** Random operands in the range `100 – 1000`
  - **Mix:** Dynamically randomizes the difficulty level for each individual question.
- **Five Operation Modes:**
  - Addition (`+`), Subtraction (`-`), Multiplication (`*`), Integer Division (`/`), and **Mix** (randomly selects a different operator on every round).
- **Immediate Visual & Audio Feedback:**
  - Console background color updates after every answer (Green for correct, Red with system alert `\a` for wrong, Yellow for draw) alongside a round configuration summary.
- **Final Scoreboard & Replay Loop:**
  - Summarizes total questions, right answers, wrong answers, and overall status (`Passed`, `Failed`, or `Draw`), with an option to start a new session immediately.

---

## 🧠 Design & Implementation Highlights

- **Clear Data Modeling (`Enums` & `Structs`):**
  - Replaced magic numbers with strongly typed enumerations (`enQuestionLevel`, `enOperationType`, `enAnswerResult`).
  - Grouped quiz configuration and final statistics into dedicated structures (`stQuiz`, `stGameResults`) instead of passing loose variables across functions.
- **Per-Round State Isolation (`Mix` Mode Handling):**
  - Because `RoundInfo` is passed by reference (`&`) to `ArithmeticQuestion()`, mutating the user's chosen level or operator directly during a `Mix` round would overwrite the original `Mix` setting for all subsequent rounds.
  - To prevent state corruption, each question copies `ChosenLevelByUser` and `ChosenOperatorByUser` into local variables (`LevelType`, `OperationType`) that resolve `Mix` values temporarily for that single round while keeping the persistent quiz configuration intact.
- **Code Reusability (Utility Functions):**
  - Reused general-purpose console and math helper utilities (`RandomNumber`, `Tabs`, `ResetScreen`, `SetScreenColor`) previously written for the **Stone Paper Scissors** project, avoiding duplicate boilerplate and focusing implementation effort on the quiz engine and validation logic.
- **Top-Down Readability:**
  - Declared all function prototypes above `main()` so the program's entry point and overall structure can be read immediately from the top of the file.

---

## 🏗️ Project & Call Hierarchy

### 1. Repository Structure
```text
CPP-Projects/
└── Personal-CPP-Projects/
    ├── Stone Paper Scissors/
    └── Math Quiz Game/
        ├── Math Quiz Game.cpp
        └── README.md
```

### 2. Function Call Hierarchy
```text
main()
 └── StartGame()
      ├── ResetScreen()
      ├── HowManyRounds()
      ├── PlayGame(NumberOfRounds)
      │    ├── QuestionLevel()
      │    ├── OperationType()
      │    └── [Loop: GameRound 1 → NumberOfRounds]
      │         ├── ArithmeticQuestion(RoundInfo)
      │         │    ├── MixLevel()          (if MixLVL)
      │         │    ├── ChosenLevel()       ──► RandomNumber()
      │         │    ├── MixOperator()       (if MixOP)
      │         │    ├── OperatorChar()
      │         │    └── CheckQuestionResult()
      │         └── PrintRoundResults(RoundInfo)
      │              ├── ChoiceLevel()
      │              ├── ChoiceOperator()
      │              └── SetScreenColor()
      │    └── WhoWonTheGame()
      ├── ShowOverScreen()
      │    └── Tabs()
      └── ShowFinalResult(GameResults)
           ├── UserStatus()
           ├── Tabs()
           └── SetScreenColor()
```

---

## 🚀 How to Compile & Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com/Ziad-Bashir/CPP-Projects.git
   ```
2. **Navigate to the project directory:**
   ```bash
   cd "CPP-Projects/Personal-CPP-Projects/Math Quiz Game"
   ```
3. **Compile and run (Windows / MinGW `g++`):**
   ```bash
   g++ "Math Quiz Game.cpp" -o math_quiz
   ./math_quiz
   ```
   *(Note: Uses Windows console commands `system("cls")` and `system("color")` for screen clearing and color feedback).*

---

## 📚 Context & Acknowledgments

- **Curriculum Reference:** Inspired by the problem-solving project specifications in Dr. Mohamed Abu Hadhoud's **Programming Advices** roadmap (*Course 5: Algorithms & Problem-Solving Level 2*), implemented independently to practice structured C++ design.
