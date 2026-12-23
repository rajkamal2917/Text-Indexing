# Text-Indexing

## 📌 Project Overview

The **Inverted Search Engine** is a file-based searching application developed using C programming. It creates an inverted index from multiple text files, allowing users to search for a particular word and identify the files in which it occurs along with its frequency.

Instead of searching through every file repeatedly, the application maintains a database using a **Hash Table and Linked Lists**, making word retrieval more efficient.

## 🚀 Features

- **Create Database:** Reads multiple text files and builds an inverted index.
- **Display Database:** Displays all indexed words, file counts, filenames, and word frequencies.
- **Search Database:** Searches for a specific word and displays the files containing it.
- **Update Database:** Restores the database from a previously saved backup file.
- **Save Database:** Stores the current database in a text file for future use.
- **File Validation:** Checks file extensions, duplicate filenames, file availability, and empty files.

## 🛠️ Technologies Used

- C Programming
- Data Structures
- Hash Tables
- Singly Linked Lists
- File Handling
- Dynamic Memory Allocation
- Makefile
- GCC Compiler

## 🧠 Data Structures Used

### 1. Hash Table
- Uses an array of 27 indices.
- Words are indexed based on their first character.
- Each index points to a linked list of words.

### 2. Main Linked List
- Stores unique words.
- Maintains the total number of files containing each word.
- Each node points to a sub-linked list.

### 3. Sub Linked List
- Stores filenames.
- Maintains the frequency of each word in the corresponding file.

### Database Structure

Each word is maintained as a main node, and its corresponding file information is maintained using subnodes.

## 📂 Project Structure

```text
Inverted_search/
│
├── main.c
├── main.h
├── common.c
├── common.h
├── create.c
├── display.c
├── search.c
├── update.c
├── save.c
├── Makefile
│
├── f1.txt
├── f2.txt
├── f3.txt
│
└── README.md
```

## ⚙️ Compilation

Compile the project using the Makefile:

```bash
make
```

Alternatively, compile manually:

```bash
gcc main.c create.c display.c search.c update.c common.c save.c -o inverted_search
```

## ▶️ Execution

Run the application by providing text files as command-line arguments:

```bash
./a.out f1.txt f2.txt f3.txt
```

## 📋 Application Menu

```text
1. Create database
2. Display database
3. Search database
4. Update database
5. Save database
6. Exit
```

### Operations

1. **Create:** Builds the inverted index from the input files.
2. **Display:** Displays the complete database.
3. **Search:** Searches for a word and displays its occurrence count in each file.
4. **Update:** Loads an existing database from a backup file.
5. **Save:** Saves the current database into a `.txt` file.
6. **Exit:** Terminates the application.

## 💡 Key Challenges & Learnings

- Implementing an inverted index using hash tables and linked lists.
- Managing collisions by maintaining linked lists at hash table indices.
- Handling multiple files and tracking word frequencies.
- Implementing file operations for database creation, saving, and restoration.
- Managing memory dynamically using `malloc()` and linked list operations.
- Organizing a multi-file C project using header files and Makefile.

## 👨‍💻 Author

**RajKamal V**

