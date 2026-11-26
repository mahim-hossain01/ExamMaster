# File Storage Specification — No Database

## 1. Storage decision

Use local text files only. Do not use a database, embedded database, SQL engine, cloud database, or remote persistence service.

Suggested files:
- `data/admin.txt`
- `data/students.txt`
- `data/questions.txt`
- `data/exams.txt`
- `data/results.txt`

## 2. FileManager responsibility

Centralize persistence through `FileManager`. Other classes should request load/save operations through a service or repository interface rather than independently opening files throughout the codebase.

FileManager should:
- Check file existence and open status.
- Create required data files/folders when appropriate.
- Read records safely.
- Validate parsed fields.
- Handle malformed or incomplete lines without crashing.
- Save updates safely.
- Report failures to the UI through controller/service results.
- Avoid silently overwriting data after a read failure.

## 3. Record format

Choose a simple, documented, line-based format that safely handles spaces and delimiters in names/question text. Prefer a clearly specified escaping strategy or length-prefixed fields. Do not assume that splitting every line on spaces will work.

Document:
- Field order.
- Field separator or escaping rules.
- Record version if useful.
- How empty fields are represented.
- How malformed records are handled.

Do not change the storage format later without a migration plan and user approval.

## 4. Data persistence requirements

- Student registration must persist after restart.
- Student updates/deletions must persist.
- Question additions/updates/deletions must persist.
- Exam definitions and selected question IDs must persist.
- Results and exam history must persist.
- Leaderboard can be rebuilt from saved results when the application starts.

## 5. Password note

The approved academic prototype default Admin credentials are:
- Username: `admin`
- Initial password: `admin123`

Allow Admin to change the password.

Plain-text password storage is not appropriate for a production authentication system. For this academic local prototype, explain the limitation in documentation. Do not claim that this is production-secure. If password hashing is proposed, explain the implementation/dependency implications and ask the user before adding external libraries.

Do not display the default password in normal dashboard UI or logs. A setup instruction may document it for the project owner.

## 6. Backup and corruption handling

- Do not truncate a valid data file before confirming that replacement data can be written.
- Prefer writing to a temporary file and replacing the old file only after a successful write, where supported.
- Explain how the user can back up the `data/` folder.
- Handle missing files by initializing empty/default data only when safe.
- Do not silently discard malformed records; report or log a useful diagnostic.
