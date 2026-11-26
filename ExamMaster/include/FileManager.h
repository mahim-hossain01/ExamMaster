#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include "DynamicArray.h"
#include "Question.h"
#include "Student.h"
#include "Admin.h"
#include "Result.h"

class FileManager {
public:
    static const std::string STUDENTS_FILE;
    static const std::string ADMINS_FILE;
    static const std::string QUESTIONS_FILE;
    static const std::string RESULTS_FILE;    // NEW

    // Load functions
    static DynamicArray<Student>  loadStudents();
    static DynamicArray<Admin>    loadAdmins();
    static DynamicArray<Question> loadQuestions();
    static DynamicArray<Result>   loadResults();              // NEW
    static DynamicArray<Result>   loadResultsForStudent(const std::string& studentID); // NEW

    // Save functions (full rewrite)
    static void saveStudents (const DynamicArray<Student>&  students);
    static void saveAdmins   (const DynamicArray<Admin>&    admins);
    static void saveQuestions(const DynamicArray<Question>& questions);

    // Append functions (single record)
    static void appendStudent (const Student&  s);
    static void appendAdmin   (const Admin&    a);
    static void appendQuestion(const Question& q);
    static void appendResult  (const Result&   r);            // NEW

    static bool fileExists(const std::string& filename);
    static void seedDefaultData();
};

#endif // FILE_MANAGER_H
