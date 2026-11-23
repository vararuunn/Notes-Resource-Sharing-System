#include <iostream>
#include <fstream>
using namespace std;

class BookmarkManager {
private:
    int ids[100];   // Stores bookmarked resource IDs
    int count;      // Number of bookmarks

public:
    BookmarkManager() {
        count = 0;
    }

    // Load bookmarks from file
    void loadBookmarks() {
        ifstream file("bookmarks.txt");
        count = 0;

        while (file >> ids[count] && count < 100) {
            count++;
        }

        file.close();
    }

    // Save bookmarks in file
    void saveBookmarks() {
        ofstream file("bookmarks.txt");

        for (int i = 0; i < count; i++) {
            file << ids[i] << endl;
        }

        file.close();
    }

    // Add a bookmark
    void addBookmark(int id) {
        // Check whether ID is already saved
        for (int i = 0; i < count; i++) {
            if (ids[i] == id) {
                cout << "Already bookmarked!\n";
                return;
            }
        }

        if (count == 100) {
            cout << "Bookmark list is full!\n";
            return;
        }

        ids[count] = id;
        count++;

        saveBookmarks();
        cout << "Bookmark added!\n";
    }

    // Remove a bookmark
    void removeBookmark(int id) {
        int position = -1;

        // Find the ID
        for (int i = 0; i < count; i++) {
            if (ids[i] == id) {
                position = i;
                break;
            }
        }

        if (position == -1) {
            cout << "Bookmark not found!\n";
            return;
        }

        // Move remaining IDs one position left
        for (int i = position; i < count - 1; i++) {
            ids[i] = ids[i + 1];
        }

        count--;
        saveBookmarks();
        cout << "Bookmark removed!\n";
    }

    // Display all bookmarks
    void displayBookmarks() {
        if (count == 0) {
            cout << "No bookmarks available.\n";
            return;
        }

        cout << "\nBookmarked Resource IDs:\n";

        for (int i = 0; i < count; i++) {
            cout << ids[i] << endl;
        }
    }
};

/*
HOW TO USE IN YOUR PROJECT:

1. Save this file as BookmarkManager.cpp in the same folder as main.cpp.

2. Add this line in main.cpp:
       #include "BookmarkManager.cpp"

3. Inside main(), before the menu loop, write:
       BookmarkManager bookmarks;
       bookmarks.loadBookmarks();

4. Add three unused menu options:
       15. Add Bookmark
       16. Remove Bookmark
       17. Display Bookmarks

5. Add these cases inside your existing switch:

       case 15: {
           int id;
           cout << "Enter resource ID: ";
           cin >> id;
           bookmarks.addBookmark(id);
           break;
       }

       case 16: {
           int id;
           cout << "Enter resource ID: ";
           cin >> id;
           bookmarks.removeBookmark(id);
           break;
       }

       case 17:
           bookmarks.displayBookmarks();
           break;

Use different menu numbers if 15, 16, or 17 are already occupied.
Compile as usual:
       g++ main.cpp -o main

This simple version saves resource IDs in bookmarks.txt.
*/
