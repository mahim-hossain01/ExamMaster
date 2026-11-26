// ============================================================
//  Question.cpp  —  Implementation of the Question class
// ============================================================

#include "../include/Question.h"
#include <iostream>
#include <sstream>    // std::stringstream — for parsing file lines

// --------------------------------------------------------
//  Default Constructor
//  Initializes with safe default values.
// --------------------------------------------------------
Question::Question()
    : questionID(""), questionText(""),
      correctOption(1), points(10), category("General")
{
    options[0] = options[1] = options[2] = options[3] = "";
}

// --------------------------------------------------------
//  Parameterized Constructor
// --------------------------------------------------------
Question::Question(std::string id, std::string text,
                   std::string optA, std::string optB,
                   std::string optC, std::string optD,
                   int correct, int pts, std::string cat)
    : questionID(id), questionText(text),
      correctOption(correct), points(pts), category(cat)
{
    options[0] = optA;
    options[1] = optB;
    options[2] = optC;
    options[3] = optD;
}

// --------------------------------------------------------
//  display()
//  Prints the question in a clean, exam-style format.
//  If showAnswer is true (admin view), reveals the answer.
// --------------------------------------------------------
void Question::display(bool showAnswer) const {
    std::cout << "\n";
    std::cout << "  [" << questionID << "] " << questionText << "\n";
    std::cout << "  Category : " << category
              << "  | Points: " << points << "\n";
    std::cout << "  ------------------------------------------\n";

    // Display options A through D
    char label = 'A';
    for (int i = 0; i < 4; i++) {
        std::cout << "  " << label << ") " << options[i];
        // Mark the correct answer if showAnswer is true
        if (showAnswer && (i + 1) == correctOption) {
            std::cout << "  ✓ CORRECT";
        }
        std::cout << "\n";
        label++;
    }

    if (showAnswer) {
        std::cout << "  Correct Option: "
                  << static_cast<char>('A' + correctOption - 1) << "\n";
    }
}

// --------------------------------------------------------
//  Getters
// --------------------------------------------------------
std::string Question::getQuestionID()    const { return questionID;    }
std::string Question::getQuestionText()  const { return questionText;  }
int         Question::getCorrectOption() const { return correctOption; }
int         Question::getPoints()        const { return points;        }
std::string Question::getCategory()      const { return category;      }

std::string Question::getOption(int i) const {
    if (i >= 0 && i < 4) return options[i];
    return "";
}

// --------------------------------------------------------
//  Setters
// --------------------------------------------------------
void Question::setQuestionText(std::string text)  { questionText   = text; }
void Question::setOption(int i, std::string opt)   { if (i>=0 && i<4) options[i] = opt; }
void Question::setCorrectOption(int opt)            { correctOption  = opt;  }
void Question::setPoints(int pts)                   { points         = pts;  }
void Question::setCategory(std::string cat)         { category       = cat;  }

// ============================================================
//  FILE SERIALIZATION
//  Format: ID|TEXT|OPT_A|OPT_B|OPT_C|OPT_D|CORRECT|POINTS|CATEGORY
//
//  We use '|' (pipe) as a delimiter because question text
//  may contain commas. Pipes are uncommon in English text.
// ============================================================

// --------------------------------------------------------
//  toFileString()
//  Converts this Question into a single line for the file.
// --------------------------------------------------------
std::string Question::toFileString() const {
    return questionID      + "|" +
           questionText    + "|" +
           options[0]      + "|" +
           options[1]      + "|" +
           options[2]      + "|" +
           options[3]      + "|" +
           std::to_string(correctOption) + "|" +
           std::to_string(points)        + "|" +
           category;
}

// --------------------------------------------------------
//  fromFileString()
//  Parses one pipe-separated line back into this Question.
//  Returns true on success, false if the line is malformed.
// --------------------------------------------------------
bool Question::fromFileString(const std::string& line) {
    if (line.empty()) return false;

    std::stringstream ss(line);
    std::string token;
    std::string parts[9];
    int i = 0;

    // Split by '|' into up to 9 parts
    while (std::getline(ss, token, '|') && i < 9) {
        parts[i++] = token;
    }

    if (i < 9) return false;  // Not enough fields — corrupted line

    questionID    = parts[0];
    questionText  = parts[1];
    options[0]    = parts[2];
    options[1]    = parts[3];
    options[2]    = parts[4];
    options[3]    = parts[5];
    correctOption = std::stoi(parts[6]);
    points        = std::stoi(parts[7]);
    category      = parts[8];

    return true;
}
