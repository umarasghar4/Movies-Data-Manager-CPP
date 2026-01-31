/*
 Movies Data Manager
 By Mahnoor Ahmed Khan (24i - 2540) & Umar Asghar (24i - 2532)
 */

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// helper class for string operations
class Utils {
public:

    // converting to lowercase
    static string toLower(string s) {
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                s[i] = s[i] + 32;
            }
        }
        return s;
    }

    // checks if substring exists
    static bool containsString(string text, string query) {
        string t = toLower(text);
        string q = toLower(query);

        if (q.length() > t.length()) return false;

        // checking every character
        for (int i = 0; i <= (int)t.length() - (int)q.length(); i++) {
            int j;
            for (j = 0; j < (int)q.length(); j++) {
                if (t[i + j] != q[j]) {
                    break;
                }
            }
            if (j == (int)q.length()) {
                return true;
            }
        }
        return false;
    }

    // removing special characters and spaces
    static string cleanString(string str) {
        if (str.empty()) return "";

        string clean = "";
        for (int i = 0; i < (int)str.length(); i++) {
            unsigned char c = (unsigned char)str[i];
            // only keeping normal ascii
            if (c >= 32 && c <= 126) {
                clean += (char)c;
            }
        }

        // removing spaces from start
        int start = 0;
        while (start < (int)clean.length() && clean[start] == ' ') start++;

        // removing spaces from end
        int end = (int)clean.length() - 1;
        while (end >= 0 && clean[end] == ' ') end--;

        if (end < start) return "";

        return clean.substr(start, end - start + 1);
    }

    // string to int conversion
    static int toInt(string s) {
        if (s.empty()) return 0;
        int res = 0;
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] >= '0' && s[i] <= '9') {
                res = res * 10 + (s[i] - '0');
            }
        }
        return res;
    }

    // string to double conversion
    static double toDouble(string s) {
        if (s.empty()) return 0.0;
        double res = 0.0;
        int i = 0;

        while (i < (int)s.length() && s[i] != '.') {
            if (s[i] >= '0' && s[i] <= '9') res = res * 10 + (s[i] - '0');
            i++;
        }

        if (i < (int)s.length() && s[i] == '.') {
            i++;
            double fraction = 0.1;
            while (i < (int)s.length()) {
                if (s[i] >= '0' && s[i] <= '9') {
                    res = res + (s[i] - '0') * fraction;
                    fraction *= 0.1;
                }
                i++;
            }
        }
        return res;
    }
};

// --- DATA STRUCTURES ---

// generic node class
template <typename T>
struct GenNode {
    T data;
    GenNode* next;
    GenNode(T val) {
        data = val;
        next = nullptr;
    }
};

// basic linked list implementation
template <typename T>
class LinkedList {
public:
    GenNode<T>* head;
    LinkedList() { head = nullptr; }

    // insert at head
    void insert(T val) {
        GenNode<T>* n = new GenNode<T>(val);
        n->next = head;
        head = n;
    }

    // searching in list
    bool contains(T val) {
        GenNode<T>* temp = head;
        while (temp) {
            if (temp->data == val) return true;
            temp = temp->next;
        }
        return false;
    }

    bool isEmpty() { return head == nullptr; }
};

// node for queue
template <typename T>
struct QNode {
    T data;
    QNode* next;
    QNode(T val) { data = val; next = nullptr; }
};

// queue class
template <typename T>
class Queue {
    QNode<T>* front;
    QNode<T>* rear;
public:
    Queue() { front = rear = nullptr; }

    void enqueue(T val) {
        QNode<T>* temp = new QNode<T>(val);
        if (rear == nullptr) {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    T dequeue() {
        if (front == nullptr) return T();
        QNode<T>* temp = front;
        T data = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        return data;
    }

    bool isEmpty() { return front == nullptr; }
};

// node for stack
template <typename T>
struct SNode {
    T data;
    SNode* next;
    SNode(T val) { data = val; next = nullptr; }
};

// stack class
template <typename T>
class Stack {
    SNode<T>* topNode;
public:
    Stack() { topNode = nullptr; }

    void push(T val) {
        SNode<T>* temp = new SNode<T>(val);
        temp->next = topNode;
        topNode = temp;
    }

    T pop() {
        if (topNode == nullptr) return T();
        SNode<T>* temp = topNode;
        T data = temp->data;
        topNode = topNode->next;
        delete temp;
        return data;
    }

    bool isEmpty() { return topNode == nullptr; }
};

// class to hold movie info
class Movie {
public:
    string title;
    string director;
    int year;
    double rating;
    string actors[10];
    int actorCount;
    string genres[10];
    int genreCount;

    Movie() {
        year = 0; rating = 0.0; actorCount = 0; genreCount = 0;
    }

    void addActor(string actor) {
        string cleanName = Utils::cleanString(actor);
        // checking limits
        if (!cleanName.empty() && actorCount < 10) {
            actors[actorCount++] = cleanName;
        }
    }

    void addGenre(string genre) {
        string cleanGenre = Utils::cleanString(genre);
        if (!cleanGenre.empty() && genreCount < 10) {
            genres[genreCount++] = cleanGenre;
        }
    }

    // display function
    void display() {
        cout << "\n------------------------------------------------" << endl;
        cout << "Title:    [" << title << "]" << endl;
        cout << "Director: " << director << endl;
        cout << "Year:     " << year << endl;
        cout << "Rating:   " << rating << "/10" << endl;
        cout << "Cast:     ";
        for (int i = 0; i < actorCount; i++) {
            cout << actors[i] << (i < actorCount - 1 ? ", " : "");
        }
        cout << endl;
        cout << "Genres:   ";
        for (int i = 0; i < genreCount; i++) {
            cout << genres[i] << (i < genreCount - 1 ? ", " : "");
        }
        cout << endl;
        cout << "------------------------------------------------" << endl;
    }
};

// tree node
struct AVLNode {
    Movie data;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(Movie m) {
        data = m; left = right = nullptr; height = 1;
    }
};

// AVL tree implementation
class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* N) {
        if (N == nullptr) return 0;
        return N->height;
    }

    int max(int a, int b) { return (a > b) ? a : b; }

    // rotating right
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    // rotating left
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    int getBalance(AVLNode* N) {
        if (N == nullptr) return 0;
        return height(N->left) - height(N->right);
    }

    // insertion helper
    AVLNode* insertNode(AVLNode* Node, Movie key) {
        if (Node == nullptr) return new AVLNode(key);

        if (key.title < Node->data.title)
            Node->left = insertNode(Node->left, key);
        else if (key.title > Node->data.title)
            Node->right = insertNode(Node->right, key);
        else return Node;

        Node->height = 1 + max(height(Node->left), height(Node->right));
        int balance = getBalance(Node);

        // balancing the tree
        if (balance > 1 && key.title < Node->left->data.title)
            return rightRotate(Node);
        if (balance < -1 && key.title > Node->right->data.title)
            return leftRotate(Node);
        if (balance > 1 && key.title > Node->left->data.title) {
            Node->left = leftRotate(Node->left);
            return rightRotate(Node);
        }
        if (balance < -1 && key.title < Node->right->data.title) {
            Node->right = rightRotate(Node->right);
            return leftRotate(Node);
        }
        return Node;
    }

    // recursive search
    Movie* searchNode(AVLNode* root, string title) {
        if (root == nullptr) return nullptr;
        if (root->data.title == title) return &(root->data);
        if (root->data.title < title) return searchNode(root->right, title);
        return searchNode(root->left, title);
    }

    // search partial match
    Movie* searchPartialNode(AVLNode* root, string query) {
        if (root == nullptr) return nullptr;

        if (Utils::containsString(root->data.title, query)) {
            return &(root->data);
        }

        Movie* found = searchPartialNode(root->left, query);
        if (found) return found;
        return searchPartialNode(root->right, query);
    }

    // inorder traversal to list
    void inorderDump(AVLNode* root, LinkedList<Movie*>& list) {
        if (root == nullptr) return;
        inorderDump(root->left, list);
        list.insert(&(root->data));
        inorderDump(root->right, list);
    }

public:
    AVLTree() { root = nullptr; }
    void insert(Movie m) { root = insertNode(root, m); }
    Movie* search(string title) { return searchNode(root, title); }
    Movie* searchPartial(string query) { return searchPartialNode(root, query); }

    LinkedList<Movie*> getAllMovies() {
        LinkedList<Movie*> list;
        inorderDump(root, list);
        return list;
    }
};

// hash table for actors and directors
class HashTable {
    static const int TABLE_SIZE = 2003; // using a prime number
    LinkedList<Movie*> table[TABLE_SIZE];

    // basic hash function
    int hashFunction(string key) {
        unsigned long hash = 5381;
        for (int i = 0; i < (int)key.length(); i++) {
            hash = ((hash << 5) + hash) + key[i];
        }
        return hash % TABLE_SIZE;
    }

public:
    void insert(string key, Movie* moviePtr) {
        if (key.empty()) return;
        int index = hashFunction(key);
        table[index].insert(moviePtr);
    }

    LinkedList<Movie*>* get(string key) {
        int index = hashFunction(key);
        return &table[index];
    }
};

// graph vertex
struct Vertex {
    Movie* movie;
    LinkedList<Movie*> neighbors;
    Vertex* next;
    Vertex(Movie* m) { movie = m; next = nullptr; }
};

class Graph {
private:
    Vertex* head;

    Vertex* findVertex(Movie* m) {
        Vertex* temp = head;
        while (temp) {
            if (temp->movie == m) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

public:
    Graph() { head = nullptr; }

    void addVertex(Movie* m) {
        if (!findVertex(m)) {
            Vertex* v = new Vertex(m);
            v->next = head;
            head = v;
        }
    }

    // adding edge between movies
    void addEdge(Movie* src, Movie* dest) {
        if (src == dest) return;
        Vertex* vSrc = findVertex(src);
        Vertex* vDest = findVertex(dest);

        if (vSrc && vDest) {
            if (!vSrc->neighbors.contains(dest)) vSrc->neighbors.insert(dest);
            if (!vDest->neighbors.contains(src)) vDest->neighbors.insert(src);
        }
    }

    // BFS implementation
    void recommend(Movie* startNode) {
        if (!startNode) return;
        cout << "\n--- Recommendations based on '" << startNode->title << "' ---" << endl;

        LinkedList<Movie*> visited;
        Queue<Movie*> q;
        q.enqueue(startNode);
        visited.insert(startNode);

        int count = 0;
        while (!q.isEmpty() && count < 15) {
            Movie* current = q.dequeue();
            Vertex* v = findVertex(current);

            if (current != startNode) {
                cout << count + 1 << ". " << current->title << " (" << current->year << ")" << endl;
                count++;
            }

            if (v) {
                GenNode<Movie*>* neighbor = v->neighbors.head;
                while (neighbor) {
                    if (!visited.contains(neighbor->data)) {
                        visited.insert(neighbor->data);
                        q.enqueue(neighbor->data);
                    }
                    neighbor = neighbor->next;
                }
            }
        }
        if (count == 0) cout << "No connections found." << endl;
    }

    // BFS for path finding
    void findShortestPath(Movie* start, Movie* end) {
        if (!start || !end) return;
        cout << "\nFinding connection between [" << start->title << "] and [" << end->title << "]..." << endl;

        Queue<Movie*> q;
        q.enqueue(start);

        // tracking path
        struct TraceNode {
            Movie* current;
            Movie* parent;
            TraceNode(Movie* c, Movie* p) { current = c; parent = p; }
        };

        LinkedList<TraceNode*> trace;
        trace.insert(new TraceNode(start, nullptr));

        bool found = false;
        while (!q.isEmpty()) {
            Movie* curr = q.dequeue();
            if (curr == end) { found = true; break; }

            Vertex* v = findVertex(curr);
            if (v) {
                GenNode<Movie*>* neighbor = v->neighbors.head;
                while (neighbor) {
                    bool isVisited = false;
                    GenNode<TraceNode*>* t = trace.head;
                    while (t) {
                        if (t->data->current == neighbor->data) {
                            isVisited = true;
                            break;
                        }
                        t = t->next;
                    }

                    if (!isVisited) {
                        trace.insert(new TraceNode(neighbor->data, curr));
                        q.enqueue(neighbor->data);
                    }
                    neighbor = neighbor->next;
                }
            }
        }

        if (found) {
            cout << "\nConnection Path Found:\n";
            Stack<string> pathStack;
            Movie* crawl = end;
            while (crawl != nullptr) {
                pathStack.push(crawl->title);
                if (crawl == start) break;

                // going back to find parent
                GenNode<TraceNode*>* t = trace.head;
                Movie* parent = nullptr;
                while (t) {
                    if (t->data->current == crawl) {
                        parent = t->data->parent;
                        break;
                    }
                    t = t->next;
                }
                crawl = parent;
            }
            while (!pathStack.isEmpty()) {
                cout << pathStack.pop();
                if (!pathStack.isEmpty()) cout << " -> ";
            }
            cout << endl;
        }
        else {
            cout << "No connection exists." << endl;
        }
    }

    // helper for recursion
    void dfsHelper(Movie* current, LinkedList<Movie*>& visited, int& count, int maxResults, Movie* startNode) {
        if (count >= maxResults) return;

        visited.insert(current);

        // skip the first one
        if (current != startNode) {
            cout << count + 1 << ". " << current->title << " (" << current->year << ")" << endl;
            count++;
        }

        Vertex* v = findVertex(current);
        if (v) {
            GenNode<Movie*>* neighbor = v->neighbors.head;
            while (neighbor && count < maxResults) {
                if (!visited.contains(neighbor->data)) {
                    dfsHelper(neighbor->data, visited, count, maxResults, startNode);
                }
                neighbor = neighbor->next;
            }
        }
    }

    // DFS for recommendations
    void recommendDFS(Movie* startNode) {
        if (!startNode) return;
        cout << "\n--- DFS Recommendations based on '" << startNode->title << "' ---" << endl;

        LinkedList<Movie*> visited;
        int count = 0;
        dfsHelper(startNode, visited, count, 15, startNode);

        if (count == 0) cout << "No connections found." << endl;
    }

    // DFS path finding
    void findPathDFS(Movie* start, Movie* end) {
        if (!start || !end) return;
        cout << "\nFinding connection (DFS) between [" << start->title << "] and [" << end->title << "]..." << endl;

        LinkedList<Movie*> visited;
        Stack<Movie*> path;

        if (dfsPathHelper(start, end, visited, path)) {
            cout << "\nConnection Path Found (DFS):\n";
            Stack<string> reverseStack;
            while (!path.isEmpty()) {
                reverseStack.push(path.pop()->title);
            }
            while (!reverseStack.isEmpty()) {
                cout << reverseStack.pop();
                if (!reverseStack.isEmpty()) cout << " -> ";
            }
            cout << endl;
        }
        else {
            cout << "No connection exists." << endl;
        }
    }

    // recursive helper for path
    bool dfsPathHelper(Movie* current, Movie* target, LinkedList<Movie*>& visited, Stack<Movie*>& path) {
        visited.insert(current);
        path.push(current);

        if (current == target) {
            return true;
        }

        Vertex* v = findVertex(current);
        if (v) {
            GenNode<Movie*>* neighbor = v->neighbors.head;
            while (neighbor) {
                if (!visited.contains(neighbor->data)) {
                    if (dfsPathHelper(neighbor->data, target, visited, path)) {
                        return true;
                    }
                }
                neighbor = neighbor->next;
            }
        }

        // backtrack
        path.pop();
        return false;
    }

    // exploring graph with DFS
    void exploreGraphDFS(Movie* startNode) {
        if (!startNode) return;
        cout << "\n--- DFS Graph Exploration from '" << startNode->title << "' ---" << endl;

        LinkedList<Movie*> visited;
        Stack<Movie*> stack;
        stack.push(startNode);

        int count = 0;
        while (!stack.isEmpty() && count < 20) {
            Movie* current = stack.pop();

            if (visited.contains(current)) continue;

            visited.insert(current);
            cout << count + 1 << ". " << current->title << " (" << current->year << ") - Rating: " << current->rating << endl;
            count++;

            Vertex* v = findVertex(current);
            if (v) {
                GenNode<Movie*>* neighbor = v->neighbors.head;
                while (neighbor) {
                    if (!visited.contains(neighbor->data)) {
                        stack.push(neighbor->data);
                    }
                    neighbor = neighbor->next;
                }
            }
        }

        if (count == 0) cout << "No movies explored." << endl;
    }
};

// manager class
class MovieManager {
    AVLTree movieTree;
    HashTable actorIndex;
    HashTable directorIndex;
    Graph movieGraph;

    // manual csv splitting
    int splitCSV(const string& line, string* fields, int maxFields) {
        int count = 0;
        string current = "";
        bool inQuotes = false;
        for (int i = 0; i < (int)line.length(); i++) {
            char c = line[i];
            if (c == '"') inQuotes = !inQuotes;
            else if (c == ',' && !inQuotes) {
                if (count < maxFields) fields[count++] = current;
                current = "";
            }
            else {
                current += c;
            }
        }
        if (count < maxFields) fields[count++] = current;
        return count;
    }

public:

    void showTopRatedMovies() {
        cout << "\n--- TOP RATED MOVIES ---" << endl;
        cout << "How many top movies would you like to see? (1-50): ";
        int n;
        cin >> n;
        cin.ignore();

        if (n < 1) n = 1;
        if (n > 50) n = 50;

        LinkedList<Movie*> allMovies = movieTree.getAllMovies();

        int totalCount = 0;
        GenNode<Movie*>* counter = allMovies.head;
        while (counter) {
            totalCount++;
            counter = counter->next;
        }

        if (totalCount == 0) {
            cout << "No movies in database." << endl;
            return;
        }

        // array for sorting
        Movie** movieArray = new Movie * [totalCount];
        GenNode<Movie*>* curr = allMovies.head;
        int idx = 0;
        while (curr) {
            movieArray[idx++] = curr->data;
            curr = curr->next;
        }

        // sorting using simple selection sort
        for (int i = 0; i < totalCount - 1; i++) {
            int maxIdx = i;
            for (int j = i + 1; j < totalCount; j++) {
                if (movieArray[j]->rating > movieArray[maxIdx]->rating) {
                    maxIdx = j;
                }
            }
            if (maxIdx != i) {
                Movie* temp = movieArray[i];
                movieArray[i] = movieArray[maxIdx];
                movieArray[maxIdx] = temp;
            }
        }

        cout << "\nTop " << n << " Highest Rated Movies:\n" << endl;
        cout << "Rank | Rating | Year | Title" << endl;
        cout << "-----+--------+------+------------------------------------------" << endl;

        int displayCount = (n < totalCount) ? n : totalCount;
        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1);
            if (i + 1 < 10) cout << "    | ";
            else cout << "   | ";

            cout << movieArray[i]->rating << "  | ";
            cout << movieArray[i]->year << " | ";
            cout << movieArray[i]->title << endl;
        }

        // memory cleanup
        delete[] movieArray;
    }

    void showTopRatedByGenre() {
        string input;
        cout << "\nEnter Genre (e.g., Action, Drama, Comedy): ";
        getline(cin, input);
        string query = Utils::cleanString(input);

        if (query.empty()) {
            cout << "Invalid genre." << endl;
            return;
        }

        cout << "How many top movies would you like to see? (1-30): ";
        int n;
        cin >> n;
        cin.ignore();

        if (n < 1) n = 1;
        if (n > 30) n = 30;

        LinkedList<Movie*> allMovies = movieTree.getAllMovies();

        int matchCount = 0;
        GenNode<Movie*>* curr = allMovies.head;
        while (curr) {
            Movie* m = curr->data;
            for (int i = 0; i < m->genreCount; i++) {
                if (Utils::containsString(m->genres[i], query)) {
                    matchCount++;
                    break;
                }
            }
            curr = curr->next;
        }

        if (matchCount == 0) {
            cout << "No movies found for genre '" << query << "'." << endl;
            return;
        }

        Movie** genreMovies = new Movie * [matchCount];
        curr = allMovies.head;
        int idx = 0;
        while (curr) {
            Movie* m = curr->data;
            for (int i = 0; i < m->genreCount; i++) {
                if (Utils::containsString(m->genres[i], query)) {
                    genreMovies[idx++] = m;
                    break;
                }
            }
            curr = curr->next;
        }

        // sorting
        for (int i = 0; i < matchCount - 1; i++) {
            int maxIdx = i;
            for (int j = i + 1; j < matchCount; j++) {
                if (genreMovies[j]->rating > genreMovies[maxIdx]->rating) {
                    maxIdx = j;
                }
            }
            if (maxIdx != i) {
                Movie* temp = genreMovies[i];
                genreMovies[i] = genreMovies[maxIdx];
                genreMovies[maxIdx] = temp;
            }
        }

        cout << "\nTop Rated Movies in Genre: " << query << "\n" << endl;
        cout << "Rank | Rating | Year | Title" << endl;
        cout << "-----+--------+------+------------------------------------------" << endl;

        int displayCount = (n < matchCount) ? n : matchCount;
        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1);
            if (i + 1 < 10) cout << "    | ";
            else cout << "   | ";

            cout << genreMovies[i]->rating << "  | ";
            cout << genreMovies[i]->year << " | ";
            cout << genreMovies[i]->title << endl;
        }

        delete[] genreMovies;
    }

    void showTopRatedByYearRange() {
        int startYear, endYear;
        cout << "\nEnter start year: ";
        cin >> startYear;
        cout << "Enter end year: ";
        cin >> endYear;
        cin.ignore();

        if (startYear > endYear) {
            int temp = startYear;
            startYear = endYear;
            endYear = temp;
        }

        cout << "How many top movies would you like to see? (1-30): ";
        int n;
        cin >> n;
        cin.ignore();

        if (n < 1) n = 1;
        if (n > 30) n = 30;

        LinkedList<Movie*> allMovies = movieTree.getAllMovies();

        int matchCount = 0;
        GenNode<Movie*>* curr = allMovies.head;
        while (curr) {
            Movie* m = curr->data;
            if (m->year >= startYear && m->year <= endYear) {
                matchCount++;
            }
            curr = curr->next;
        }

        if (matchCount == 0) {
            cout << "No movies found between " << startYear << " and " << endYear << "." << endl;
            return;
        }

        Movie** yearMovies = new Movie * [matchCount];
        curr = allMovies.head;
        int idx = 0;
        while (curr) {
            Movie* m = curr->data;
            if (m->year >= startYear && m->year <= endYear) {
                yearMovies[idx++] = m;
            }
            curr = curr->next;
        }

        // sorting
        for (int i = 0; i < matchCount - 1; i++) {
            int maxIdx = i;
            for (int j = i + 1; j < matchCount; j++) {
                if (yearMovies[j]->rating > yearMovies[maxIdx]->rating) {
                    maxIdx = j;
                }
            }
            if (maxIdx != i) {
                Movie* temp = yearMovies[i];
                yearMovies[i] = yearMovies[maxIdx];
                yearMovies[maxIdx] = temp;
            }
        }

        cout << "\nTop Rated Movies (" << startYear << "-" << endYear << "):\n" << endl;
        cout << "Rank | Rating | Year | Title" << endl;
        cout << "-----+--------+------+------------------------------------------" << endl;

        int displayCount = (n < matchCount) ? n : matchCount;
        for (int i = 0; i < displayCount; i++) {
            cout << (i + 1);
            if (i + 1 < 10) cout << "    | ";
            else cout << "   | ";

            cout << yearMovies[i]->rating << "  | ";
            cout << yearMovies[i]->year << " | ";
            cout << yearMovies[i]->title << endl;
        }

        delete[] yearMovies;
    }

    void recommendDFSInterface() {
        string input;
        cout << "Enter Movie Title: ";
        getline(cin, input);
        Movie* m = movieTree.searchPartial(Utils::cleanString(input));
        if (m) movieGraph.recommendDFS(m);
        else cout << "Movie not found." << endl;
    }

    void connectionDFSInterface() {
        string t1, t2;
        cout << "Enter First Movie: ";
        getline(cin, t1);
        cout << "Enter Second Movie: ";
        getline(cin, t2);
        Movie* m1 = movieTree.searchPartial(Utils::cleanString(t1));
        Movie* m2 = movieTree.searchPartial(Utils::cleanString(t2));
        if (m1 && m2) movieGraph.findPathDFS(m1, m2);
        else cout << "One or both movies not found." << endl;
    }

    void exploreGraphInterface() {
        string input;
        cout << "Enter Movie Title to explore graph from: ";
        getline(cin, input);
        Movie* m = movieTree.searchPartial(Utils::cleanString(input));
        if (m) movieGraph.exploreGraphDFS(m);
        else cout << "Movie not found." << endl;
    }


    void loadData(string filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }
        string line;
        getline(file, line); // ignore header
        cout << "Parsing file..." << endl;
        string fields[100];
        while (getline(file, line)) {
            if (line.empty()) continue;
            int fieldCount = splitCSV(line, fields, 100);
            if (fieldCount < 26) continue;

            Movie m;
            m.title = Utils::cleanString(fields[11]);
            m.director = Utils::cleanString(fields[1]);
            m.year = Utils::toInt(fields[23]);
            m.rating = Utils::toDouble(fields[25]);

            if (m.title.empty() || m.year == 0) continue;

            // adding actors
            m.addActor(fields[10]);
            m.addActor(fields[6]);
            m.addActor(fields[14]);

            // genres logic
            string genreStr = fields[9];
            string tempG = "";
            for (int i = 0; i < (int)genreStr.length(); i++) {
                if (genreStr[i] == '|') {
                    m.addGenre(tempG); tempG = "";
                }
                else tempG += genreStr[i];
            }
            if (!tempG.empty()) m.addGenre(tempG);

            movieTree.insert(m);
            Movie* stored = movieTree.search(m.title);

            // update indexes
            if (stored) {
                if (!m.director.empty()) directorIndex.insert(m.director, stored);
                for (int i = 0; i < m.actorCount; i++) actorIndex.insert(m.actors[i], stored);
                movieGraph.addVertex(stored);
            }
        }
        buildConnections();
    }

    void buildConnections() {
        cout << "Building Graph connections..." << endl;
        LinkedList<Movie*> all = movieTree.getAllMovies();
        GenNode<Movie*>* curr = all.head;
        while (curr) {
            Movie* m = curr->data;
            if (!m->director.empty()) {
                LinkedList<Movie*>* list = directorIndex.get(m->director);
                GenNode<Movie*>* peer = list->head;
                while (peer) {
                    if (peer->data != m) movieGraph.addEdge(m, peer->data);
                    peer = peer->next;
                }
            }
            for (int i = 0; i < m->actorCount; i++) {
                LinkedList<Movie*>* list = actorIndex.get(m->actors[i]);
                GenNode<Movie*>* peer = list->head;
                while (peer) {
                    if (peer->data != m) movieGraph.addEdge(m, peer->data);
                    peer = peer->next;
                }
            }
            curr = curr->next;
        }
        cout << "System Ready." << endl;
    }

    void searchInterface() {
        string input;
        cout << "Enter Movie Title: ";
        getline(cin, input);
        Movie* m = movieTree.searchPartial(Utils::cleanString(input));
        if (m) m->display();
        else cout << "Not Found." << endl;
    }

    void recommendInterface() {
        string input;
        cout << "Enter Movie Title: ";
        getline(cin, input);
        Movie* m = movieTree.searchPartial(Utils::cleanString(input));
        if (m) movieGraph.recommend(m);
        else cout << "Movie not found." << endl;
    }

    void connectionInterface() {
        string t1, t2;
        cout << "Enter First Movie: ";
        getline(cin, t1);
        cout << "Enter Second Movie: ";
        getline(cin, t2);
        Movie* m1 = movieTree.searchPartial(Utils::cleanString(t1));
        Movie* m2 = movieTree.searchPartial(Utils::cleanString(t2));
        if (m1 && m2) movieGraph.findShortestPath(m1, m2);
        else cout << "One or both movies not found." << endl;
    }

    void searchByActorInterface() {
        string input;
        cout << "Enter Actor Name (Partial allowed): ";
        getline(cin, input);
        string query = Utils::cleanString(input);

        LinkedList<Movie*> all = movieTree.getAllMovies();

        // finding first match
        string targetActor = "";
        GenNode<Movie*>* curr = all.head;
        while (curr) {
            Movie* m = curr->data;
            for (int i = 0; i < m->actorCount; i++) {
                if (Utils::containsString(m->actors[i], query)) {
                    targetActor = m->actors[i];
                    break;
                }
            }
            if (!targetActor.empty()) break;
            curr = curr->next;
        }

        if (targetActor.empty()) {
            cout << "No actor found matching '" << query << "'." << endl;
            return;
        }

        cout << "\n--- Showing movies starring " << targetActor << " ---" << endl;
        curr = all.head;
        int count = 0;
        while (curr && count < 15) {
            Movie* m = curr->data;
            bool found = false;
            for (int i = 0; i < m->actorCount; i++) {
                if (m->actors[i] == targetActor) {
                    found = true;
                    break;
                }
            }

            if (found) {
                cout << count + 1 << ". " << m->title << " (" << m->year << ") - Rating: " << m->rating << endl;
                count++;
            }
            curr = curr->next;
        }
    }

    void searchByDirectorInterface() {
        string input;
        cout << "Enter Director Name (Partial allowed): ";
        getline(cin, input);
        string query = Utils::cleanString(input);

        LinkedList<Movie*> all = movieTree.getAllMovies();

        string targetDirector = "";
        GenNode<Movie*>* curr = all.head;
        while (curr) {
            Movie* m = curr->data;
            if (Utils::containsString(m->director, query)) {
                targetDirector = m->director;
                break;
            }
            curr = curr->next;
        }

        if (targetDirector.empty()) {
            cout << "No director found matching '" << query << "'." << endl;
            return;
        }

        cout << "\n--- Showing movies directed by " << targetDirector << " ---" << endl;
        curr = all.head;
        int count = 0;
        while (curr && count < 15) {
            Movie* m = curr->data;

            if (m->director == targetDirector) {
                cout << count + 1 << ". " << m->title << " (" << m->year << ") - Rating: " << m->rating << endl;
                count++;
            }
            curr = curr->next;
        }
    }
};



int main() {
    MovieManager app;
    app.loadData("movie_metadata.csv");

    while (true) {
        cout << "\n====== MOVIE DATA MANAGER ======" << endl;
        cout << "\n--- SEARCH FEATURES ---" << endl;
        cout << "1.  Search Movie by Title" << endl;
        cout << "2.  Search by Actor" << endl;
        cout << "3.  Search by Director" << endl;

        cout << "\n--- RECOMMENDATION FEATURES ---" << endl;
        cout << "4.  Get Recommendations (BFS)" << endl;
        cout << "5.  Get Recommendations (DFS)" << endl;

        cout << "\n--- CONNECTION FEATURES ---" << endl;
        cout << "6.  Find Connection Path (BFS)" << endl;
        cout << "7.  Find Connection Path (DFS)" << endl;
        cout << "8.  Explore Graph (DFS)" << endl;

        cout << "\n--- TOP RATED FEATURES ---" << endl;
        cout << "9.  Top Rated Movies (Overall)" << endl;
        cout << "10. Top Rated by Genre" << endl;
        cout << "11. Top Rated by Year Range" << endl;

        cout << "\n12. Exit" << endl;
        cout << "\nChoice: ";

        int c;
        if (!(cin >> c)) break;
        cin.ignore();

        switch (c) {
        case 1:  app.searchInterface(); break;
        case 2:  app.searchByActorInterface(); break;
        case 3:  app.searchByDirectorInterface(); break;
        case 4:  app.recommendInterface(); break;
        case 5:  app.recommendDFSInterface(); break;
        case 6:  app.connectionInterface(); break;
        case 7:  app.connectionDFSInterface(); break;
        case 8:  app.exploreGraphInterface(); break;
        case 9:  app.showTopRatedMovies(); break;
        case 10: app.showTopRatedByGenre(); break;
        case 11: app.showTopRatedByYearRange(); break;
        case 12:
            cout << "\nThank you for using Movie Data Manager!" << endl;
            return 0;
        default:
            cout << "\n** Invalid choice! Please try again. **" << endl;
        }
    }
    return 0;
}