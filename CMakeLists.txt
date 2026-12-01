cmake_minimum_required(VERSION 3.21)

project(MCQMaster VERSION 1.0 LANGUAGES CXX)

# Use C++17 for the Project
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the Required Qt 6 Modules
find_package(Qt6 6.5 REQUIRED COMPONENTS
    Quick
    QuickControls2
)

# Enable the Standard Qt Project Setup
qt_standard_project_setup(REQUIRES 6.5)

# Create the Desktop Application and Add C++ Source Files
qt_add_executable(appMCQMaster
    main.cpp
    src/Question.cpp
    src/Array.cpp
    src/LinkedList.cpp
    src/Stack.cpp
    src/Exam.cpp
    src/Result.cpp
)

# Add the Header File Directory
target_include_directories(appMCQMaster PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Mark Theme.qml as a QML Singleton
set_source_files_properties(qml/Theme.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE
)

# Add QML Screens to the Application Module
qt_add_qml_module(appMCQMaster
    URI MCQMaster
    VERSION 1.0
    QML_FILES
        qml/Theme.qml
        qml/components/LineIcon.qml
        qml/components/SidebarItem.qml
        qml/components/PillTab.qml
        qml/components/AppButton.qml
        qml/components/AppTextField.qml
        qml/components/StatCard.qml
        qml/components/QuestionRow.qml
        qml/components/ConfirmDialog.qml
        qml/Main.qml
        qml/Login.qml
        qml/AdminDashboard.qml
        qml/StudentDashboard.qml
        qml/QuestionManagement.qml
        qml/ExamManagement.qml
        qml/Examination.qml
        qml/Result.qml
)

# Link Qt Libraries with the Application
target_link_libraries(appMCQMaster PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
)

# Create the Data Folder and Copy Initial JSON Files to the Build Directory
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/data)

configure_file(
    data/questions.json
    ${CMAKE_CURRENT_BINARY_DIR}/data/questions.json
    COPYONLY
)

configure_file(
    data/exam.json
    ${CMAKE_CURRENT_BINARY_DIR}/data/exam.json
    COPYONLY
)

configure_file(
    data/results.json
    ${CMAKE_CURRENT_BINARY_DIR}/data/results.json
    COPYONLY
)
