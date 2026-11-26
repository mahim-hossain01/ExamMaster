// ============================================================
//  Exam.cpp  —  Implementation of the Exam engine
// ============================================================

#include "../include/Exam.h"
#include "../include/FileManager.h"
#include "../include/Stack.h"
#include <iostream>
#include <cstdlib>    // rand(), srand()
#include <ctime>      // time() for seeding random + timestamp
#include <limits>
#include <iomanip>

// ============================================================
//  Constructor
//  Loads questions from file. If numQuestions == 0, use all.
//  If numQuestions > available, capped to what's available.
// ============================================================
Exam::Exam(std::string ownerID, std::string ownerName, int numQuestions)
    : examOwnerID(ownerID), examOwnerName(ownerName),
      scoreObtained(0), maxScore(0), correctCount(0)
{
    // Load all available questions from file
    DynamicArray<Question> allQuestions = FileManager::loadQuestions();

    // Determine how many to use
    int available = allQuestions.getSize();
    if (available == 0) {
        questionCount = 0;
        return;
    }

    // Cap to available if numQuestions = 0 or too large
    if (numQuestions <= 0 || numQuestions > available) {
        questionCount = available;
    } else {
        questionCount = numQuestions;
    }

    // Copy the first 'questionCount' questions into our member array
    for (int i = 0; i < questionCount; i++) {
        questions.pushBack(allQuestions[i]);
    }

    // Shuffle for variety
    shuffle();

    // Calculate maximum possible score
    for (int i = 0; i < questionCount; i++) {
        maxScore += questions[i].getPoints();
    }
}

// ============================================================
//  shuffle()  —  Fisher-Yates algorithm
//
//  STEP BY STEP:
//    i = 4 → pick random j in [0,4] → swap [4] with [j]
//    i = 3 → pick random j in [0,3] → swap [3] with [j]
//    i = 2 → pick random j in [0,2] → swap [2] with [j]
//    i = 1 → pick random j in [0,1] → swap [1] with [j]
//
//  Result: perfectly randomized order.
// ============================================================
void Exam::shuffle() {
    // Seed the random number generator with current time
    srand(static_cast<unsigned int>(time(nullptr)));

    for (int i = questionCount - 1; i > 0; i--) {
        // Generate a random index j between 0 and i (inclusive)
        int j = rand() % (i + 1);

        // Swap questions[i] and questions[j]
        Question temp  = questions[i];
        questions[i]   = questions[j];
        questions[j]   = temp;
    }
}

// ============================================================
//  getCurrentTimestamp()
//  Uses C standard library <ctime> to get current date and time.
// ============================================================
std::string Exam::getCurrentTimestamp() const {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);

    char buffer[20];
    // Format: "YYYY-MM-DD HH:MM"
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", t);
    return std::string(buffer);
}

// ============================================================
//  displayProgress()
//  Shows a progress header above each question.
// ============================================================
void Exam::displayProgress(int current, int total) const {
    std::cout << "\n";
    std::cout << "  =========================================\n";
    std::cout << "   Question " << current << " of " << total;
    std::cout << "  |  Score so far: " << scoreObtained << "/" << maxScore << "\n";
    std::cout << "  =========================================\n";
}

// ============================================================
//  run()  —  THE MAIN EXAM LOOP
//
//  FLOW:
//    1. Check there are questions to show
//    2. Loop through each question:
//       a. Display progress header
//       b. Display question (without showing answer)
//       c. Read student's answer (1–4), validate it
//       d. Check if correct → add points
//       e. Show instant feedback (✓ or ✗)
//    3. After all questions → build and return Result
// ============================================================
Result Exam::run() {
    // Edge case: no questions in the database
    if (questionCount == 0) {
        std::cout << "\n  ✗ No questions available in the system.\n";
        std::cout << "    Please ask an admin to add questions first.\n";
        // Return an empty result
        return Result("", examOwnerID, examOwnerName,
                      getCurrentTimestamp(), 0, 0, 0, 0);
    }

    // --------------------------------------------------------
    //  Exam start banner
    // --------------------------------------------------------
    std::cout << "\n";
    std::cout << "  ╔═══════════════════════════════════════╗\n";
    std::cout << "  ║            EXAM STARTING              ║\n";
    std::cout << "  ║  Student : " << std::left << std::setw(26)
              << examOwnerName << "║\n";
    std::cout << "  ║  Total Q : " << std::left << std::setw(26)
              << questionCount << "║\n";
    std::cout << "  ║  Max Score: " << std::left << std::setw(25)
              << maxScore << "║\n";
    std::cout << "  ╚═══════════════════════════════════════╝\n";
    std::cout << "\n  Press ENTER to begin the exam...";
    std::cin.get();

    // --------------------------------------------------------
    //  Main question loop
    //  Missed or skipped questions are pushed onto a Stack
    //  so the student can review them after the exam.
    // --------------------------------------------------------
    Stack<Question> reviewStack;

    for (int i = 0; i < questionCount; i++) {

        // Clear screen and show progress
        std::cout << "\033[2J\033[H";   // ANSI clear (works on most terminals)
        displayProgress(i + 1, questionCount);

        // Show the question WITHOUT revealing the answer
        questions[i].display(false);
        std::cout << "\n  Your answer (1=A  2=B  3=C  4=D  0=Skip): ";

        // ---- Read and validate answer ----
        int answer = -1;
        while (true) {
            if (std::cin >> answer && answer >= 0 && answer <= 4) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  Please enter 0 to 4: ";
        }

        // ---- Check answer ----
        if (answer == 0) {
            // Student skipped this question
            reviewStack.push(questions[i]);
            std::cout << "\n  ⊙ Skipped.\n";
            std::cout << "  Correct answer was: "
                      << static_cast<char>('A' + questions[i].getCorrectOption() - 1)
                      << ") " << questions[i].getOption(questions[i].getCorrectOption() - 1)
                      << "\n";
        }
        else if (answer == questions[i].getCorrectOption()) {
            // Correct!
            int pts = questions[i].getPoints();
            scoreObtained += pts;
            correctCount++;
            std::cout << "\n  ✓ CORRECT!  +" << pts << " points\n";
        }
        else {
            // Wrong answer — push to review stack and show correct answer
            reviewStack.push(questions[i]);
            std::cout << "\n  ✗ WRONG.\n";
            std::cout << "  You answered  : "
                      << static_cast<char>('A' + answer - 1)
                      << ") " << questions[i].getOption(answer - 1) << "\n";
            std::cout << "  Correct answer: "
                      << static_cast<char>('A' + questions[i].getCorrectOption() - 1)
                      << ") " << questions[i].getOption(questions[i].getCorrectOption() - 1)
                      << "\n";
        }

        // Brief pause before next question
        std::cout << "\n  Press ENTER for next question...";
        std::cin.get();
    }

    // --------------------------------------------------------
    //  Build the Result object
    // --------------------------------------------------------
    std::string timestamp = getCurrentTimestamp();

    // Generate a simple unique result ID: StudentID + timestamp digits
    std::string rid = examOwnerID + "_";
    for (char c : timestamp) {
        if (c != '-' && c != ' ' && c != ':') rid += c;
    }

    Result result(rid, examOwnerID, examOwnerName, timestamp,
                  questionCount, correctCount, scoreObtained, maxScore);

    // Show the full result card
    std::cout << "\033[2J\033[H";
    result.display(true);

    // Save result to file
    FileManager::appendResult(result);

    // --------------------------------------------------------
    //  Stack Review: offer to review missed/skipped questions
    // --------------------------------------------------------
    if (!reviewStack.isEmpty()) {
        std::cout << "\n  You missed/skipped " << reviewStack.getSize()
                  << " question(s). Review them now? (y/n): ";
        char rev;
        std::cin >> rev;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (rev == 'y' || rev == 'Y') {
            std::cout << "\n  ========== MISSED QUESTIONS REVIEW ==========\n";
            while (!reviewStack.isEmpty()) {
                Question missed = reviewStack.pop();
                missed.display(true);   // true = reveal correct answer
                std::cout << "  ---------------------------------------------\n";
            }
        }
    }

    return result;
}
