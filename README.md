\# Notes and Resource Sharing System



A C++ console-based project that helps students manage, organize, and access study materials in one place. It uses Object-Oriented Programming, Data Structures, Algorithms, and File Handling.



\## About the Project



The Notes and Resource Sharing System allows students to store study resources such as notes, books, PDFs, websites, and other learning materials. Users can manage resources, search for specific materials, track likes, and test their knowledge through quizzes.



The project has been developed using C++ and includes different modules for resource management, quizzes, and graph traversal.



\## Features



\### Resource Management

\- Add new study resources.

\- Display all available resources.

\- Search resources by title (case-insensitive).

\- Edit existing resource details.

\- Delete resources.

\- Like resources.

\- Open resource files or links.

\- View subject-wise resource statistics.



\### Search and Organization

\- Filter resources by subject.

\- Filter resources by resource type.

\- Sort resources according to likes.

\- Manage resources using a dynamically allocated array.



\### Quiz System

\- Add quiz questions.

\- Display available questions.

\- Attempt quizzes.

\- Calculate and display quiz scores.

\- Save quiz questions for future sessions.



\### Graph Algorithms

\- Represent resources using a graph.

\- Connect resources belonging to the same subject.

\- Perform Breadth First Search (BFS).

\- Perform Depth First Search (DFS).

\- Use a queue for BFS and a stack for DFS.



\### File Handling

\- Save resource information in `resources.txt`.

\- Load previously saved resources when the program starts.

\- Store quiz questions in `questions.txt`.

\- Maintain data between program executions.



\## Project Modules



| File | Description |

|---|---|

| `main.cpp` | Main function and menu-driven interface |

| `Resource.cpp` | Stores and manages individual resource details |

| `User.cpp` | User and Student classes |

| `ResourceManager.cpp` | Main resource management operations |

| `ResourceFeatures.cpp` | Additional resource operations such as filtering and sorting |

| `Quiz.cpp` | Quiz management and scoring |

| `ResourceGraph.cpp` | Graph creation and BFS/DFS traversal |



\## Concepts Used



\*\*Object-Oriented Programming\*\*

\- Classes and Objects

\- Encapsulation

\- Inheritance

\- Polymorphism

\- Constructors and Member Functions



\*\*Data Structures and Algorithms\*\*

\- Dynamic Arrays

\- Linear Search

\- Bubble Sort

\- Graphs

\- Adjacency Lists

\- Breadth First Search (BFS)

\- Depth First Search (DFS)

\- Queue and Stack



\*\*File Handling\*\*

\- Reading from files

\- Writing to files

\- Saving and loading data



\## Technologies Used



\- Programming Language: C++

\- Compiler: GCC / MinGW

\- IDE: Visual Studio Code

\- Version Control: Git and GitHub



\## How to Run the Project



\### Requirements

\- C++ compiler (GCC or MinGW)

\- Visual Studio Code or any C++ editor



\### Step 1: Clone the Repository



```bash

git clone https://github.com/vararuunn/Notes-Resource-Sharing-System.git

```



\### Step 2: Open the Project Folder



```bash

cd Notes-Resource-Sharing-System

```



\### Step 3: Compile the Project



```bash

g++ main.cpp -o main

```



\### Step 4: Run the Project



On Windows PowerShell:



```powershell

.\\main

```



\*\*Note:\*\* The project includes its implementation files through `main.cpp`, so compile `main.cpp` only. Resource files such as `resources.txt` and `questions.txt` are created or used by the program for data storage.



\## Team Members



\- \*\*Varun Kumar\*\* – Resource Manager Module

\- \*\*Rishav Negi\*\* – User and Student Module

\- \*\*Shorya Barthwal\*\* – Resource Module

\- \*\*Sarthak Silswal\*\* – Main Program and Menu



\## Future Improvements



\- Bookmark and favourite resources.

\- Student login and authentication.

\- Smart resource recommendations.

\- Online resource sharing between students.

\- Improved user interface.



\---



\*\*Project:\*\* Notes and Resource Sharing System  

\*\*Language:\*\* C++  

\*\*Type:\*\* Console-Based Application  

\*\*Developed as a team project.\*\*

