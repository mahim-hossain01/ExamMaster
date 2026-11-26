// ============================================================
//  Result.cpp  —  Implementation of the Result class
// ============================================================

#include "../include/Result.h"
#include <iostream>
#include <sstream>
#include <iomanip>   // std::fixed, std::setprecision

// --------------------------------------------------------
//  Default Constructor
// --------------------------------------------------------
Result::Result()
    : resultID(""), studentID(""), studentName(""),
      examDate(""), totalQuestions(0), correctAnswers(0),
      scoreObtained(0), maxScore(0), percentage(0.0)
{}

// --------------------------------------------------------
//  Parameterized Constructor
//  Percentage is calculated automatically.
// --------------------------------------------------------
Result::Result(std::string rid, std::string sid, std::string sName,
               std::string date, int totalQ, int correct,
               int scored, int maxS)
    : resultID(rid), studentID(sid), studentName(sName),
      examDate(date), totalQuestions(totalQ), correctAnswers(correct),
      scoreObtained(scored), maxScore(maxS)
{
    // Calculate percentage; guard against division by zero
    if (maxScore > 0) {
        percentage = (static_cast<double>(scoreObtained) / maxScore) * 100.0;
    } else {
        percentage = 0.0;
    }
}

// --------------------------------------------------------
//  getGrade()
//  Returns a letter grade based on percentage.
// --------------------------------------------------------
std::string Result::getGrade() const {
    if (percentage >= 90.0) return "A+";
    if (percentage >= 80.0) return "A";
    if (percentage >= 70.0) return "B";
    if (percentage >= 60.0) return "C";
    if (percentage >= 50.0) return "D";
    return "F";
}

// --------------------------------------------------------
//  display()
//  'detailed = false' → compact one-liner (for history list)
//  'detailed = true'  → full result card (after exam ends)
// --------------------------------------------------------
void Result::display(bool detailed) const {
    if (!detailed) {
        // Compact view for history list
        std::cout << "  [" << examDate << "]  "
                  << "Score: " << scoreObtained << "/" << maxScore
                  << "  (" << std::fixed << std::setprecision(1)
                  << percentage << "%)  Grade: " << getGrade() << "\n";
        return;
    }

    // Full result card
    std::cout << "\n";
    std::cout << "  ╔═══════════════════════════════════════╗\n";
    std::cout << "  ║          EXAM RESULT SUMMARY          ║\n";
    std::cout << "  ╠═══════════════════════════════════════╣\n";
    std::cout << "  ║  Student  : " << std::left << std::setw(26)
              << studentName << "║\n";
    std::cout << "  ║  ID       : " << std::left << std::setw(26)
              << studentID   << "║\n";
    std::cout << "  ║  Date     : " << std::left << std::setw(26)
              << examDate    << "║\n";
    std::cout << "  ╠═══════════════════════════════════════╣\n";
    std::cout << "  ║  Questions Attempted : " << std::left << std::setw(16)
              << totalQuestions << "║\n";
    std::cout << "  ║  Correct Answers     : " << std::left << std::setw(16)
              << correctAnswers << "║\n";
    std::cout << "  ║  Wrong Answers       : " << std::left << std::setw(16)
              << (totalQuestions - correctAnswers) << "║\n";
    std::cout << "  ╠═══════════════════════════════════════╣\n";
    std::cout << "  ║  Score     : " << scoreObtained << " / " << maxScore
              << std::string(22 - std::to_string(scoreObtained).length()
                             - std::to_string(maxScore).length(), ' ')
              << "║\n";

    // Percentage and grade row
    std::ostringstream pctStream;
    pctStream << std::fixed << std::setprecision(1) << percentage << "%";
    std::string pctStr = pctStream.str();
    std::string gradeStr = "Grade: " + getGrade();

    std::cout << "  ║  " << pctStr
              << std::string(37 - 2 - pctStr.length() - gradeStr.length(), ' ')
              << gradeStr << "  ║\n";
    std::cout << "  ╚═══════════════════════════════════════╝\n";
}

// --------------------------------------------------------
//  Getters
// --------------------------------------------------------
std::string Result::getResultID()       const { return resultID;       }
std::string Result::getStudentID()      const { return studentID;      }
std::string Result::getStudentName()    const { return studentName;    }
std::string Result::getExamDate()       const { return examDate;       }
int         Result::getTotalQuestions() const { return totalQuestions; }
int         Result::getCorrectAnswers() const { return correctAnswers; }
int         Result::getScoreObtained()  const { return scoreObtained;  }
int         Result::getMaxScore()       const { return maxScore;       }
double      Result::getPercentage()     const { return percentage;     }

// ============================================================
//  FILE SERIALIZATION
//  Format: RID|SID|SNAME|DATE|TOTAL_Q|CORRECT|SCORED|MAX|PCT
// ============================================================

std::string Result::toFileString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << percentage;

    return resultID                      + "|" +
           studentID                     + "|" +
           studentName                   + "|" +
           examDate                      + "|" +
           std::to_string(totalQuestions)+ "|" +
           std::to_string(correctAnswers)+ "|" +
           std::to_string(scoreObtained) + "|" +
           std::to_string(maxScore)      + "|" +
           oss.str();
}

bool Result::fromFileString(const std::string& line) {
    if (line.empty()) return false;

    std::stringstream ss(line);
    std::string parts[9];
    int i = 0;
    while (std::getline(ss, parts[i], '|') && i < 9) i++;
    if (i < 9) return false;

    resultID       = parts[0];
    studentID      = parts[1];
    studentName    = parts[2];
    examDate       = parts[3];
    totalQuestions = std::stoi(parts[4]);
    correctAnswers = std::stoi(parts[5]);
    scoreObtained  = std::stoi(parts[6]);
    maxScore       = std::stoi(parts[7]);
    percentage     = std::stod(parts[8]);

    return true;
}
