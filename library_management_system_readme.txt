================================================================
           LIBRARY MANAGEMENT SYSTEM (LMS) IN C
================================================================

Author   : Niteeshram.v
ID       : v26ce3v2
Language : C (C11)

----------------------------------------------------------------
1. FEATURES
----------------------------------------------------------------
- Admin Login System (up to 3 attempts)
- Add New Book (duplicate ID & negative quantity checks)
- Update Book Details (by Book ID or Book Name)
- Remove Book (by Book ID or Book Name)
- Search Book (case-insensitive partial search by ID, Title, Author)
- View All Books (bordered ASCII table)
- Issue Book (auto issue date + 7 days due date using time.h)
- Return Book (auto return date + Rs.5/day late fine calculation)
- List Issued Books (vertical box format to prevent wrapping)
- Binary File Persistence (books.dat and issues.dat)

----------------------------------------------------------------
2. DEFAULT ADMIN CREDENTIALS
----------------------------------------------------------------
Defined in lms.h:
  Username : v26ce3v2
  Password : Niteesh@13

----------------------------------------------------------------
3. PROJECT STRUCTURE
----------------------------------------------------------------
  lms.h       - Structures, macros, credentials, prototypes
  main.c      - Admin login, main menu, program loop
  book.c      - Book CRUD operations, search, view, input helpers
  issue.c     - Date logic, issue/return, fine calc, list issued
  file_io.c   - Binary save/load for books.dat and issues.dat
  Makefile    - Build, run, clean, and distclean targets
  .gitignore  - Ignores .o files, lms binary, and .dat files

----------------------------------------------------------------
4. BUILD & RUN INSTRUCTIONS
----------------------------------------------------------------
  make            - Compile object files and build lms
  make run        - Build (if needed) and run ./lms
  make clean      - Remove .o files and lms executable
  make distclean  - Run clean and remove books.dat & issues.dat

----------------------------------------------------------------
5. FINE CALCULATION RULE
----------------------------------------------------------------
  Due Date    : Issue Date + 7 days
  Fine Amount : Number of Late Days x Rs.5

================================================================