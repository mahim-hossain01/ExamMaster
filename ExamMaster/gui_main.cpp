// ============================================================
//  gui_main.cpp  —  Native Windows (Win32 API) GUI for ExamMaster
//
//  PURPOSE:
//    Provides a clean desktop GUI without any external libraries,
//    reusing all existing OOP classes and manual data structures:
//      - DynamicArray<T>, LinkedList<T>, Stack<T>, Leaderboard (Max-Heap)
//      - User*, Student, Admin, Question, Result, FileManager
// ============================================================

#include <windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

#include "include/User.h"
#include "include/Student.h"
#include "include/Admin.h"
#include "include/Question.h"
#include "include/Result.h"
#include "include/DynamicArray.h"
#include "include/LinkedList.h"
#include "include/Stack.h"
#include "include/Leaderboard.h"
#include "include/FileManager.h"

// ============================================================
//  Control IDs
// ============================================================
enum ControlID {
    // Login screen
    ID_EDIT_EMAIL = 101,
    ID_EDIT_PASS,
    ID_BTN_LOGIN_STUDENT,
    ID_BTN_LOGIN_ADMIN,
    ID_BTN_GOTO_REGISTER,
    ID_BTN_SYS_STATS,

    // Register screen
    ID_REG_ID = 201,
    ID_REG_NAME,
    ID_REG_EMAIL,
    ID_REG_PASS,
    ID_BTN_REG_SUBMIT,
    ID_BTN_BACK_MAIN,

    // Student dashboard
    ID_BTN_TAKE_QUICK = 301,
    ID_BTN_TAKE_FULL,
    ID_BTN_VIEW_RESULTS,
    ID_BTN_VIEW_HISTORY,
    ID_BTN_LOGOUT,

    // Exam screen
    ID_RADIO_OPT_A = 401,
    ID_RADIO_OPT_B,
    ID_RADIO_OPT_C,
    ID_RADIO_OPT_D,
    ID_BTN_SUBMIT_ANS,
    ID_BTN_SKIP_Q,
    ID_BTN_REVIEW_MISSED,
    ID_BTN_BACK_DASH,

    // Admin dashboard
    ID_BTN_ADM_QUESTIONS = 501,
    ID_BTN_ADM_STUDENTS,
    ID_BTN_ADM_LEADERBOARD,

    // Admin Manage Questions
    ID_Q_ID = 601,
    ID_Q_TEXT,
    ID_Q_OPTA,
    ID_Q_OPTB,
    ID_Q_OPTC,
    ID_Q_OPTD,
    ID_Q_CORRECT,
    ID_Q_POINTS,
    ID_Q_CAT,
    ID_BTN_Q_ADD,
    ID_BTN_Q_DEL,

    // Admin Manage Students
    ID_S_DEL_ID = 701,
    ID_BTN_S_DEL
};

// ============================================================
//  GuiApp Class — manages window, font, controls, and state
// ============================================================
class GuiApp {
public:
    HWND  hwndMain;
    HFONT hFontTitle;
    HFONT hFontNormal;
    HFONT hFontMono;

    // Logged-in user state
    Student currentStudent;
    Admin   currentAdmin;
    bool    isStudentLoggedIn;
    bool    isAdminLoggedIn;

    // Exam session state
    DynamicArray<Question> examQuestions;
    Stack<Question>        missedStack;
    int                    examIndex;
    int                    examScore;
    int                    examMaxScore;
    int                    examCorrect;

    // Control handles needed for reading input
    HWND hEmail, hPass;
    HWND hRegID, hRegName, hRegEmail, hRegPass;
    HWND hRadioA, hRadioB, hRadioC, hRadioD;
    HWND hQId, hQText, hQOptA, hQOptB, hQOptC, hQOptD, hQCorrect, hQPts, hQCat;
    HWND hSDelId;

    GuiApp()
        : hwndMain(nullptr), hFontTitle(nullptr), hFontNormal(nullptr), hFontMono(nullptr),
          isStudentLoggedIn(false), isAdminLoggedIn(false),
          examIndex(0), examScore(0), examMaxScore(0), examCorrect(0),
          hEmail(nullptr), hPass(nullptr),
          hRegID(nullptr), hRegName(nullptr), hRegEmail(nullptr), hRegPass(nullptr),
          hRadioA(nullptr), hRadioB(nullptr), hRadioC(nullptr), hRadioD(nullptr),
          hQId(nullptr), hQText(nullptr), hQOptA(nullptr), hQOptB(nullptr),
          hQOptC(nullptr), hQOptD(nullptr), hQCorrect(nullptr), hQPts(nullptr), hQCat(nullptr),
          hSDelId(nullptr)
    {}

    // --------------------------------------------------------
    //  UI Helper Methods
    // --------------------------------------------------------
    void clearControls() {
        HWND child = GetWindow(hwndMain, GW_CHILD);
        while (child != nullptr) {
            HWND next = GetWindow(child, GW_HWNDNEXT);
            DestroyWindow(child);
            child = next;
        }
    }

    HWND addLabel(const std::string& text, int x, int y, int w, int h, HFONT font = nullptr) {
        HWND ctrl = CreateWindowExA(0, "STATIC", text.c_str(),
            WS_CHILD | WS_VISIBLE, x, y, w, h, hwndMain, nullptr, nullptr, nullptr);
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(font ? font : hFontNormal), TRUE);
        return ctrl;
    }

    HWND addEdit(int id, int x, int y, int w, int h, bool password = false, const std::string& initial = "") {
        DWORD style = WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL;
        if (password) style |= ES_PASSWORD;
        HWND ctrl = CreateWindowExA(0, "EDIT", initial.c_str(),
            style, x, y, w, h, hwndMain, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(hFontNormal), TRUE);
        return ctrl;
    }

    HWND addReadOnlyBox(const std::string& text, int x, int y, int w, int h) {
        HWND ctrl = CreateWindowExA(0, "EDIT", text.c_str(),
            WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
            x, y, w, h, hwndMain, nullptr, nullptr, nullptr);
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(hFontMono), TRUE);
        return ctrl;
    }

    HWND addButton(int id, const std::string& text, int x, int y, int w, int h) {
        HWND ctrl = CreateWindowExA(0, "BUTTON", text.c_str(),
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            x, y, w, h, hwndMain, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(hFontNormal), TRUE);
        return ctrl;
    }

    HWND addRadio(int id, const std::string& text, int x, int y, int w, int h, bool groupStart = false) {
        DWORD style = WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON;
        if (groupStart) style |= WS_GROUP;
        HWND ctrl = CreateWindowExA(0, "BUTTON", text.c_str(),
            style, x, y, w, h, hwndMain, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(hFontNormal), TRUE);
        return ctrl;
    }

    std::string getText(HWND hEdit) {
        int len = GetWindowTextLengthA(hEdit);
        if (len <= 0) return "";
        std::string buf(len + 1, '\0');
        GetWindowTextA(hEdit, &buf[0], len + 1);
        buf.resize(len);
        return buf;
    }

    // --------------------------------------------------------
    //  Screen 1: Main Login Screen
    // --------------------------------------------------------
    void showMainScreen() {
        clearControls();
        isStudentLoggedIn = false;
        isAdminLoggedIn   = false;

        addLabel("ExamMaster - Online Examination System", 40, 25, 600, 32, hFontTitle);
        addLabel("Data Structures & OOP Lab Project (C++ GUI)", 40, 60, 500, 22);

        addLabel("Email:", 140, 120, 100, 24);
        hEmail = addEdit(ID_EDIT_EMAIL, 250, 118, 260, 26);

        addLabel("Password:", 140, 160, 100, 24);
        hPass = addEdit(ID_EDIT_PASS, 250, 158, 260, 26, true);

        addButton(ID_BTN_LOGIN_STUDENT, "Login as Student", 140, 215, 175, 36);
        addButton(ID_BTN_LOGIN_ADMIN,   "Login as Admin",   335, 215, 175, 36);

        addButton(ID_BTN_GOTO_REGISTER, "Register New Student", 140, 270, 175, 34);
        addButton(ID_BTN_SYS_STATS,     "System Statistics",    335, 270, 175, 34);

        addLabel("Default Student: alice@uni.edu / pass123   |   Admin: hasan@uni.edu / admin123",
                 40, 350, 620, 24);
    }

    // --------------------------------------------------------
    //  Screen 2: Student Registration
    // --------------------------------------------------------
    void showRegisterScreen() {
        clearControls();
        addLabel("Register New Student", 40, 25, 400, 32, hFontTitle);

        addLabel("Student ID (e.g. STU003):", 100, 90,  180, 24);
        hRegID = addEdit(ID_REG_ID, 290, 88, 250, 26);

        addLabel("Full Name:", 100, 130, 180, 24);
        hRegName = addEdit(ID_REG_NAME, 290, 128, 250, 26);

        addLabel("Email:", 100, 170, 180, 24);
        hRegEmail = addEdit(ID_REG_EMAIL, 290, 168, 250, 26);

        addLabel("Password:", 100, 210, 180, 24);
        hRegPass = addEdit(ID_REG_PASS, 290, 208, 250, 26, true);

        addButton(ID_BTN_REG_SUBMIT, "Create Account", 200, 270, 160, 36);
        addButton(ID_BTN_BACK_MAIN,  "Back",           380, 270, 120, 36);
    }

    // --------------------------------------------------------
    //  Screen 3: Student Dashboard
    // --------------------------------------------------------
    void showStudentDashboard() {
        clearControls();
        addLabel("Student Dashboard", 40, 20, 400, 32, hFontTitle);

        std::ostringstream info;
        info << "Name: " << currentStudent.getName()
             << "   |   ID: " << currentStudent.getUserID()
             << "   |   Exams Taken: " << currentStudent.getTotalExamsTaken()
             << "   |   Avg Score: " << std::fixed << std::setprecision(1)
             << currentStudent.getAverageScore() << "%";
        addLabel(info.str(), 40, 65, 640, 26);

        addButton(ID_BTN_TAKE_QUICK,   "Take Quick Quiz (5 Qs)", 140, 120, 200, 40);
        addButton(ID_BTN_TAKE_FULL,    "Take Full Exam (All Qs)", 360, 120, 200, 40);
        addButton(ID_BTN_VIEW_RESULTS, "View Recent Results",     140, 180, 200, 40);
        addButton(ID_BTN_VIEW_HISTORY, "View Full Exam History",  360, 180, 200, 40);
        addButton(ID_BTN_LOGOUT,       "Logout",                  250, 250, 200, 36);
    }

    // --------------------------------------------------------
    //  Screen 4: Live Exam Question
    // --------------------------------------------------------
    void startExam(int maxCount) {
        DynamicArray<Question> all = FileManager::loadQuestions();
        if (all.isEmpty()) {
            MessageBoxA(hwndMain, "No questions available. Ask an Admin to add questions.", "ExamMaster", MB_ICONWARNING);
            return;
        }

        // Fisher-Yates shuffle
        srand(static_cast<unsigned int>(time(nullptr)));
        for (int i = all.getSize() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            Question tmp = all[i];
            all[i] = all[j];
            all[j] = tmp;
        }

        examQuestions.clear();
        missedStack.clear();
        int count = (maxCount <= 0 || maxCount > all.getSize()) ? all.getSize() : maxCount;
        examMaxScore = 0;
        for (int i = 0; i < count; i++) {
            examQuestions.pushBack(all[i]);
            examMaxScore += all[i].getPoints();
        }

        examIndex   = 0;
        examScore   = 0;
        examCorrect = 0;
        showExamQuestion();
    }

    void showExamQuestion() {
        clearControls();
        if (examIndex >= examQuestions.getSize()) {
            finishExam();
            return;
        }

        const Question& q = examQuestions[examIndex];
        std::ostringstream hdr;
        hdr << "Question " << (examIndex + 1) << " of " << examQuestions.getSize()
            << "   |   Category: " << q.getCategory()
            << "   |   Points: " << q.getPoints();
        addLabel(hdr.str(), 40, 20, 620, 28, hFontTitle);

        addLabel(q.getQuestionText(), 40, 65, 620, 50);

        hRadioA = addRadio(ID_RADIO_OPT_A, "A) " + q.getOption(0), 50, 130, 600, 28, true);
        hRadioB = addRadio(ID_RADIO_OPT_B, "B) " + q.getOption(1), 50, 165, 600, 28);
        hRadioC = addRadio(ID_RADIO_OPT_C, "C) " + q.getOption(2), 50, 200, 600, 28);
        hRadioD = addRadio(ID_RADIO_OPT_D, "D) " + q.getOption(3), 50, 235, 600, 28);

        addButton(ID_BTN_SUBMIT_ANS, "Submit Answer", 160, 295, 160, 38);
        addButton(ID_BTN_SKIP_Q,     "Skip Question", 350, 295, 160, 38);
    }

    void submitExamAnswer(bool skipped) {
        int chosen = 0;
        if (!skipped) {
            if      (SendMessageA(hRadioA, BM_GETCHECK, 0, 0) == BST_CHECKED) chosen = 1;
            else if (SendMessageA(hRadioB, BM_GETCHECK, 0, 0) == BST_CHECKED) chosen = 2;
            else if (SendMessageA(hRadioC, BM_GETCHECK, 0, 0) == BST_CHECKED) chosen = 3;
            else if (SendMessageA(hRadioD, BM_GETCHECK, 0, 0) == BST_CHECKED) chosen = 4;

            if (chosen == 0) {
                MessageBoxA(hwndMain, "Please select an option (A-D) or click Skip.", "ExamMaster", MB_ICONINFORMATION);
                return;
            }
        }

        const Question& q = examQuestions[examIndex];
        if (chosen == q.getCorrectOption()) {
            examScore += q.getPoints();
            examCorrect++;
            MessageBoxA(hwndMain, "Correct!", "Feedback", MB_ICONINFORMATION);
        } else {
            missedStack.push(q);
            std::string msg = skipped ? "Skipped.\nCorrect answer: " : "Wrong.\nCorrect answer: ";
            msg += static_cast<char>('A' + q.getCorrectOption() - 1);
            msg += ") " + q.getOption(q.getCorrectOption() - 1);
            MessageBoxA(hwndMain, msg.c_str(), "Feedback", MB_ICONWARNING);
        }

        examIndex++;
        showExamQuestion();
    }

    void finishExam() {
        clearControls();
        time_t now = time(nullptr);
        struct tm* t = localtime(&now);
        char dateBuf[20];
        strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d %H:%M", t);
        std::string timestamp(dateBuf);

        std::string rid = currentStudent.getUserID() + "_";
        for (char c : timestamp) {
            if (c != '-' && c != ' ' && c != ':') rid += c;
        }

        Result res(rid, currentStudent.getUserID(), currentStudent.getName(),
                   timestamp, examQuestions.getSize(), examCorrect, examScore, examMaxScore);
        FileManager::appendResult(res);
        currentStudent.recordExamResult(res);

        addLabel("Exam Completed!", 40, 25, 400, 32, hFontTitle);

        std::ostringstream summary;
        summary << "Student   : " << res.getStudentName() << " (" << res.getStudentID() << ")\r\n"
                << "Date      : " << res.getExamDate() << "\r\n"
                << "Questions : " << res.getTotalQuestions() << "\r\n"
                << "Correct   : " << res.getCorrectAnswers() << "\r\n"
                << "Score     : " << res.getScoreObtained() << " / " << res.getMaxScore() << "\r\n"
                << "Percent   : " << std::fixed << std::setprecision(1) << res.getPercentage() << "%\r\n"
                << "Grade     : " << res.getGrade() << "\r\n";

        addReadOnlyBox(summary.str(), 40, 75, 620, 200);

        if (!missedStack.isEmpty()) {
            addButton(ID_BTN_REVIEW_MISSED, "Review Missed Questions (Stack)", 120, 300, 240, 36);
            addButton(ID_BTN_BACK_DASH,     "Back to Dashboard",               380, 300, 180, 36);
        } else {
            addButton(ID_BTN_BACK_DASH, "Back to Dashboard", 250, 300, 200, 36);
        }
    }

    void showMissedReview() {
        clearControls();
        addLabel("Missed Questions Review (LIFO Stack)", 40, 20, 500, 32, hFontTitle);

        std::ostringstream oss;
        Stack<Question> temp = missedStack;
        int n = 1;
        while (!temp.isEmpty()) {
            Question q = temp.pop();
            oss << n++ << ". [" << q.getQuestionID() << "] " << q.getQuestionText() << "\r\n"
                << "   Correct: " << static_cast<char>('A' + q.getCorrectOption() - 1)
                << ") " << q.getOption(q.getCorrectOption() - 1) << "\r\n\r\n";
        }
        addReadOnlyBox(oss.str(), 40, 65, 620, 260);
        addButton(ID_BTN_BACK_DASH, "Back to Dashboard", 250, 340, 200, 36);
    }

    void showStudentHistory(bool recentOnly) {
        clearControls();
        addLabel(recentOnly ? "Recent Results (LinkedList)" : "Full Exam History (LinkedList)",
                 40, 20, 500, 32, hFontTitle);

        DynamicArray<Result> fromFile = FileManager::loadResultsForStudent(currentStudent.getUserID());
        LinkedList<Result> list;
        for (int i = fromFile.getSize() - 1; i >= 0; i--) {
            list.pushBack(fromFile[i]);
        }

        std::ostringstream oss;
        if (list.isEmpty()) {
            oss << "You haven't taken any exams yet.";
        } else {
            int limit = recentOnly ? (list.getSize() < 5 ? list.getSize() : 5) : list.getSize();
            for (int i = 0; i < limit; i++) {
                const Result& r = list.get(i);
                oss << "#" << (i + 1) << " [" << r.getExamDate() << "]  "
                    << "Score: " << r.getScoreObtained() << "/" << r.getMaxScore()
                    << "  (" << std::fixed << std::setprecision(1) << r.getPercentage() << "%)  "
                    << "Grade: " << r.getGrade() << "\r\n";
            }
        }

        addReadOnlyBox(oss.str(), 40, 65, 620, 260);
        addButton(ID_BTN_BACK_DASH, "Back to Dashboard", 250, 340, 200, 36);
    }

    // --------------------------------------------------------
    //  Screen 5: Admin Dashboard & Management Screens
    // --------------------------------------------------------
    void showAdminDashboard() {
        clearControls();
        addLabel("Admin Dashboard", 40, 20, 400, 32, hFontTitle);

        std::string info = "Admin: " + currentAdmin.getName() +
                           "   |   ID: " + currentAdmin.getUserID() +
                           "   |   Level: " + currentAdmin.getAdminLevel();
        addLabel(info, 40, 65, 620, 26);

        addButton(ID_BTN_ADM_QUESTIONS,   "Manage Questions",   140, 125, 200, 40);
        addButton(ID_BTN_ADM_STUDENTS,    "Manage Students",    360, 125, 200, 40);
        addButton(ID_BTN_ADM_LEADERBOARD, "View Leaderboard",   140, 185, 200, 40);
        addButton(ID_BTN_LOGOUT,          "Logout",             360, 185, 200, 40);
    }

    void showManageQuestions() {
        clearControls();
        addLabel("Manage Questions", 20, 12, 300, 28, hFontTitle);

        DynamicArray<Question> qs = FileManager::loadQuestions();
        std::ostringstream oss;
        for (int i = 0; i < qs.getSize(); i++) {
            oss << "[" << qs[i].getQuestionID() << "] (" << qs[i].getCategory() << ", "
                << qs[i].getPoints() << " pts) " << qs[i].getQuestionText() << "\r\n"
                << "  Ans: " << static_cast<char>('A' + qs[i].getCorrectOption() - 1)
                << ") " << qs[i].getOption(qs[i].getCorrectOption() - 1) << "\r\n\r\n";
        }
        addReadOnlyBox(oss.str(), 20, 45, 340, 330);

        int rx = 380;
        addLabel("ID:",       rx, 45,  70, 22); hQId      = addEdit(ID_Q_ID,      rx + 75, 43,  200, 22);
        addLabel("Text:",     rx, 73,  70, 22); hQText    = addEdit(ID_Q_TEXT,    rx + 75, 71,  200, 22);
        addLabel("Opt A:",    rx, 101, 70, 22); hQOptA    = addEdit(ID_Q_OPTA,    rx + 75, 99,  200, 22);
        addLabel("Opt B:",    rx, 129, 70, 22); hQOptB    = addEdit(ID_Q_OPTB,    rx + 75, 127, 200, 22);
        addLabel("Opt C:",    rx, 157, 70, 22); hQOptC    = addEdit(ID_Q_OPTC,    rx + 75, 155, 200, 22);
        addLabel("Opt D:",    rx, 185, 70, 22); hQOptD    = addEdit(ID_Q_OPTD,    rx + 75, 183, 200, 22);
        addLabel("Ans (1-4):",rx, 213, 70, 22); hQCorrect = addEdit(ID_Q_CORRECT, rx + 75, 211, 200, 22, false, "1");
        addLabel("Points:",   rx, 241, 70, 22); hQPts     = addEdit(ID_Q_POINTS,  rx + 75, 239, 200, 22, false, "10");
        addLabel("Category:", rx, 269, 70, 22); hQCat     = addEdit(ID_Q_CAT,     rx + 75, 267, 200, 22, false, "General");

        addButton(ID_BTN_Q_ADD,     "Add Question",    rx,       305, 130, 32);
        addButton(ID_BTN_Q_DEL,     "Delete by ID",    rx + 145, 305, 130, 32);
        addButton(ID_BTN_BACK_DASH, "Back",            rx + 70,  345, 130, 30);
    }

    void showManageStudents() {
        clearControls();
        addLabel("Manage Students", 40, 20, 400, 32, hFontTitle);

        DynamicArray<Student> students = FileManager::loadStudents();
        std::ostringstream oss;
        oss << std::left << std::setw(10) << "ID"
            << std::setw(20) << "Name"
            << std::setw(22) << "Email"
            << std::setw(8)  << "Exams" << "Avg(%)\r\n";
        oss << "-------------------------------------------------------------------\r\n";
        for (int i = 0; i < students.getSize(); i++) {
            oss << std::left << std::setw(10) << students[i].getUserID()
                << std::setw(20) << students[i].getName()
                << std::setw(22) << students[i].getEmail()
                << std::setw(8)  << students[i].getTotalExamsTaken()
                << std::fixed << std::setprecision(1) << students[i].getAverageScore() << "%\r\n";
        }
        addReadOnlyBox(oss.str(), 40, 65, 620, 230);

        addLabel("Student ID to Remove:", 40, 315, 150, 24);
        hSDelId = addEdit(ID_S_DEL_ID, 200, 313, 150, 26);
        addButton(ID_BTN_S_DEL,     "Remove Student", 370, 310, 140, 32);
        addButton(ID_BTN_BACK_DASH, "Back",           525, 310, 135, 32);
    }

    void showLeaderboardScreen() {
        clearControls();
        addLabel("Student Leaderboard (Max-Heap Priority Queue)", 40, 20, 560, 32, hFontTitle);

        DynamicArray<Student> students = FileManager::loadStudents();
        Leaderboard board(students);

        std::ostringstream oss;
        if (board.isEmpty()) {
            oss << "No students found.";
        } else {
            oss << std::left << std::setw(8) << "Rank"
                << std::setw(10) << "ID"
                << std::setw(22) << "Name"
                << std::setw(8)  << "Exams" << "Avg(%)\r\n";
            oss << "------------------------------------------------------------\r\n";
            int rank = 1;
            while (!board.isEmpty()) {
                Student s = board.extractTop();
                oss << std::left << std::setw(8) << rank++
                    << std::setw(10) << s.getUserID()
                    << std::setw(22) << s.getName()
                    << std::setw(8)  << s.getTotalExamsTaken()
                    << std::fixed << std::setprecision(1) << s.getAverageScore() << "%\r\n";
            }
        }
        addReadOnlyBox(oss.str(), 40, 65, 620, 260);
        addButton(ID_BTN_BACK_DASH, "Back to Dashboard", 250, 340, 200, 36);
    }

    // --------------------------------------------------------
    //  Button Click Handler
    // --------------------------------------------------------
    void handleCommand(int id) {
        switch (id) {
            case ID_BTN_LOGIN_STUDENT: {
                std::string email = getText(hEmail);
                std::string pass  = getText(hPass);
                DynamicArray<Student> students = FileManager::loadStudents();
                for (int i = 0; i < students.getSize(); i++) {
                    if (students[i].getEmail() == email && students[i].getPassword() == pass) {
                        currentStudent    = students[i];
                        isStudentLoggedIn = true;
                        showStudentDashboard();
                        return;
                    }
                }
                MessageBoxA(hwndMain, "Invalid student email or password.", "Login Failed", MB_ICONERROR);
                break;
            }
            case ID_BTN_LOGIN_ADMIN: {
                std::string email = getText(hEmail);
                std::string pass  = getText(hPass);
                DynamicArray<Admin> admins = FileManager::loadAdmins();
                for (int i = 0; i < admins.getSize(); i++) {
                    if (admins[i].getEmail() == email && admins[i].getPassword() == pass) {
                        currentAdmin    = admins[i];
                        isAdminLoggedIn = true;
                        showAdminDashboard();
                        return;
                    }
                }
                MessageBoxA(hwndMain, "Invalid admin email or password.", "Login Failed", MB_ICONERROR);
                break;
            }
            case ID_BTN_GOTO_REGISTER:
                showRegisterScreen();
                break;

            case ID_BTN_BACK_MAIN:
            case ID_BTN_LOGOUT:
                showMainScreen();
                break;

            case ID_BTN_REG_SUBMIT: {
                std::string idStr = getText(hRegID);
                std::string name  = getText(hRegName);
                std::string email = getText(hRegEmail);
                std::string pass  = getText(hRegPass);
                if (idStr.empty() || name.empty() || email.empty() || pass.empty()) {
                    MessageBoxA(hwndMain, "All fields are required.", "Error", MB_ICONWARNING);
                    return;
                }
                DynamicArray<Student> students = FileManager::loadStudents();
                for (int i = 0; i < students.getSize(); i++) {
                    if (students[i].getUserID() == idStr || students[i].getEmail() == email) {
                        MessageBoxA(hwndMain, "Student ID or Email already exists.", "Error", MB_ICONWARNING);
                        return;
                    }
                }
                FileManager::appendStudent(Student(idStr, name, email, pass));
                MessageBoxA(hwndMain, "Registration successful! You can now log in.", "Success", MB_ICONINFORMATION);
                showMainScreen();
                break;
            }

            case ID_BTN_SYS_STATS: {
                DynamicArray<Student>  students  = FileManager::loadStudents();
                DynamicArray<Question> questions = FileManager::loadQuestions();
                DynamicArray<Result>   results   = FileManager::loadResults();
                std::ostringstream oss;
                oss << "Registered Students : " << students.getSize()  << "\n"
                    << "Questions in Bank   : " << questions.getSize() << "\n"
                    << "Total Exams Taken   : " << results.getSize()   << "\n";
                if (!students.isEmpty()) {
                    Leaderboard board(students);
                    Student top = board.extractTop();
                    oss << "Top Student         : " << top.getName()
                        << " (" << std::fixed << std::setprecision(1) << top.getAverageScore() << "%)";
                }
                MessageBoxA(hwndMain, oss.str().c_str(), "System Statistics", MB_ICONINFORMATION);
                break;
            }

            case ID_BTN_TAKE_QUICK:    startExam(5); break;
            case ID_BTN_TAKE_FULL:     startExam(0); break;
            case ID_BTN_VIEW_RESULTS:  showStudentHistory(true);  break;
            case ID_BTN_VIEW_HISTORY:  showStudentHistory(false); break;
            case ID_BTN_SUBMIT_ANS:    submitExamAnswer(false);   break;
            case ID_BTN_SKIP_Q:        submitExamAnswer(true);    break;
            case ID_BTN_REVIEW_MISSED: showMissedReview();        break;

            case ID_BTN_BACK_DASH:
                if (isStudentLoggedIn) showStudentDashboard();
                else if (isAdminLoggedIn) showAdminDashboard();
                break;

            case ID_BTN_ADM_QUESTIONS:   showManageQuestions();   break;
            case ID_BTN_ADM_STUDENTS:    showManageStudents();    break;
            case ID_BTN_ADM_LEADERBOARD: showLeaderboardScreen(); break;

            case ID_BTN_Q_ADD: {
                std::string qid  = getText(hQId);
                std::string text = getText(hQText);
                std::string oA   = getText(hQOptA);
                std::string oB   = getText(hQOptB);
                std::string oC   = getText(hQOptC);
                std::string oD   = getText(hQOptD);
                std::string corS = getText(hQCorrect);
                std::string ptsS = getText(hQPts);
                std::string cat  = getText(hQCat);

                if (qid.empty() || text.empty() || oA.empty() || oB.empty()) {
                    MessageBoxA(hwndMain, "Please fill in Question ID, Text, and Options.", "Error", MB_ICONWARNING);
                    return;
                }
                DynamicArray<Question> qs = FileManager::loadQuestions();
                for (int i = 0; i < qs.getSize(); i++) {
                    if (qs[i].getQuestionID() == qid) {
                        MessageBoxA(hwndMain, "Duplicate Question ID.", "Error", MB_ICONWARNING);
                        return;
                    }
                }
                int cor = std::atoi(corS.c_str());
                if (cor < 1 || cor > 4) cor = 1;
                int pts = std::atoi(ptsS.c_str());
                if (pts <= 0) pts = 10;
                if (cat.empty()) cat = "General";

                FileManager::appendQuestion(Question(qid, text, oA, oB, oC, oD, cor, pts, cat));
                MessageBoxA(hwndMain, "Question added!", "Success", MB_ICONINFORMATION);
                showManageQuestions();
                break;
            }

            case ID_BTN_Q_DEL: {
                std::string qid = getText(hQId);
                DynamicArray<Question> qs = FileManager::loadQuestions();
                int idx = -1;
                for (int i = 0; i < qs.getSize(); i++) {
                    if (qs[i].getQuestionID() == qid) { idx = i; break; }
                }
                if (idx == -1) {
                    MessageBoxA(hwndMain, "Question ID not found.", "Error", MB_ICONWARNING);
                } else {
                    qs.removeAt(idx);
                    FileManager::saveQuestions(qs);
                    MessageBoxA(hwndMain, "Question deleted!", "Success", MB_ICONINFORMATION);
                    showManageQuestions();
                }
                break;
            }

            case ID_BTN_S_DEL: {
                std::string sid = getText(hSDelId);
                DynamicArray<Student> students = FileManager::loadStudents();
                int idx = -1;
                for (int i = 0; i < students.getSize(); i++) {
                    if (students[i].getUserID() == sid) { idx = i; break; }
                }
                if (idx == -1) {
                    MessageBoxA(hwndMain, "Student ID not found.", "Error", MB_ICONWARNING);
                } else {
                    students.removeAt(idx);
                    FileManager::saveStudents(students);
                    MessageBoxA(hwndMain, "Student removed!", "Success", MB_ICONINFORMATION);
                    showManageStudents();
                }
                break;
            }
        }
    }
};

// Global pointer to GuiApp instance for WndProc
static GuiApp* g_app = nullptr;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND:
            if (g_app) {
                g_app->handleCommand(LOWORD(wParam));
            }
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    FileManager::seedDefaultData();

    GuiApp app;
    g_app = &app;

    app.hFontTitle = CreateFontA(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    app.hFontNormal = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    app.hFontMono = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        FIXED_PITCH | FF_MODERN, "Consolas");

    WNDCLASSA wc = {};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = "ExamMasterGuiClass";
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    app.hwndMain = CreateWindowExA(
        0, "ExamMasterGuiClass", "ExamMaster - Online Examination System",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 720, 440,
        nullptr, nullptr, hInstance, nullptr);

    app.showMainScreen();
    ShowWindow(app.hwndMain, nCmdShow);
    UpdateWindow(app.hwndMain);

    MSG msg = {};
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    DeleteObject(app.hFontTitle);
    DeleteObject(app.hFontNormal);
    DeleteObject(app.hFontMono);
    return static_cast<int>(msg.wParam);
}
