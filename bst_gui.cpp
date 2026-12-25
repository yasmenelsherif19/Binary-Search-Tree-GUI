// Simple BST GUI - Data Structures Assignment
// BST is implemented using linked nodes (pointers).
// Compile with MinGW g++ in VS Code:
// g++ bst_gui.cpp -o BST.exe -mwindows -lgdi32 -luser32

#include <windows.h>
#include <string>
#include <sstream>
#include <map>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

Node* root = NULL;
Node* highlightedNode = NULL;
bool blinkOn = true;

HWND hInput, hOutput;
const int ID_INSERT = 1;
const int ID_DELETE = 2;
const int ID_MIN = 3;
const int ID_MAX = 4;
const int ID_PRED = 5;
const int ID_SUCC = 6;
const int ID_CLEAR = 7;

Node* insertNode(Node* node, int value) {
    if (node == NULL) return new Node(value);

    if (value < node->data)
        node->left = insertNode(node->left, value);
    else if (value > node->data)
        node->right = insertNode(node->right, value);

    return node; // duplicate values are ignored
}

Node* findMin(Node* node) {
    if (node == NULL) return NULL;
    while (node->left != NULL) node = node->left;
    return node;
}

Node* findMax(Node* node) {
    if (node == NULL) return NULL;
    while (node->right != NULL) node = node->right;
    return node;
}

Node* searchNode(Node* node, int value) {
    if (node == NULL || node->data == value) return node;
    if (value < node->data) return searchNode(node->left, value);
    return searchNode(node->right, value);
}

Node* deleteNode(Node* node, int value) {
    if (node == NULL) return NULL;

    if (value < node->data) {
        node->left = deleteNode(node->left, value);
    } else if (value > node->data) {
        node->right = deleteNode(node->right, value);
    } else {
        if (node->left == NULL) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            Node* temp = node->left;
            delete node;
            return temp;
        }

        Node* temp = findMin(node->right);
        node->data = temp->data;
        node->right = deleteNode(node->right, temp->data);
    }
    return node;
}

Node* predecessor(int value) {
    Node* current = root;
    Node* answer = NULL;

    while (current != NULL) {
        if (value > current->data) {
            answer = current;
            current = current->right;
        } else {
            current = current->left;
        }
    }
    return answer;
}

Node* successor(int value) {
    Node* current = root;
    Node* answer = NULL;

    while (current != NULL) {
        if (value < current->data) {
            answer = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return answer;
}

void deleteTree(Node* node) {
    if (node == NULL) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int countNodes(Node* node) {
    if (node == NULL) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

void putMessage(const string& message) {
    SetWindowTextA(hOutput, message.c_str());
}

bool readInput(int& value) {
    char text[100];
    GetWindowTextA(hInput, text, 100);
    string s = text;
    if (s.empty()) {
        putMessage("Please enter a number first.");
        return false;
    }

    stringstream ss(s);
    char extra;
    if (!(ss >> value) || (ss >> extra)) {
        putMessage("Please enter a valid integer.");
        return false;
    }
    return true;
}

// Assign each node an x-position according to its inorder position.
void setPositions(Node* node, int depth, int& index,
                 map<Node*, POINT>& positions, int width, int total) {
    if (node == NULL) return;

    setPositions(node->left, depth + 1, index, positions, width, total);

    index++;
    POINT p;
    p.x = 45 + index * (width - 90) / (total + 1);
    p.y = 185 + depth * 85;
    positions[node] = p;

    setPositions(node->right, depth + 1, index, positions, width, total);
}

void drawTree(HDC hdc, RECT area) {
    int total = countNodes(root);
    if (total == 0) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(100, 100, 100));
        TextOutA(hdc, 30, 210, "Tree is empty - insert numbers to start.", 40);
        return;
    }

    map<Node*, POINT> positions;
    int index = 0;
    setPositions(root, 0, index, positions, area.right, total);

    // Draw branches first, so they appear behind the nodes.
    for (map<Node*, POINT>::iterator it = positions.begin();
         it != positions.end(); ++it) {
        Node* node = it->first;
        POINT p = it->second;

        if (node->left != NULL) {
            POINT q = positions[node->left];
            MoveToEx(hdc, p.x, p.y, NULL);
            LineTo(hdc, q.x, q.y);
        }
        if (node->right != NULL) {
            POINT q = positions[node->right];
            MoveToEx(hdc, p.x, p.y, NULL);
            LineTo(hdc, q.x, q.y);
        }
    }

    // Draw nodes.
    for (map<Node*, POINT>::iterator it = positions.begin();
         it != positions.end(); ++it) {
        Node* node = it->first;
        POINT p = it->second;

        HBRUSH brush;
        if (node == highlightedNode && blinkOn)
            brush = CreateSolidBrush(RGB(255, 220, 40)); // blinking highlight
        else
            brush = CreateSolidBrush(RGB(100, 180, 245));

        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(30, 55, 85));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);

        Ellipse(hdc, p.x - 23, p.y - 23, p.x + 23, p.y + 23);

        char number[20];
        wsprintfA(number, "%d", node->data);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(10, 20, 35));
        SIZE size;
        GetTextExtentPoint32A(hdc, number, lstrlenA(number), &size);
        TextOutA(hdc, p.x - size.cx / 2, p.y - size.cy / 2,
                 number, lstrlenA(number));

        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(brush);
        DeleteObject(pen);
    }
}

void refreshWindow(HWND hwnd) {
    InvalidateRect(hwnd, NULL, TRUE);
    UpdateWindow(hwnd);
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        hInput = CreateWindowA("EDIT", "",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
            20, 18, 120, 28, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "Insert", WS_CHILD | WS_VISIBLE,
            150, 18, 75, 28, hwnd, (HMENU)ID_INSERT, NULL, NULL);
        CreateWindowA("BUTTON", "Delete", WS_CHILD | WS_VISIBLE,
            230, 18, 75, 28, hwnd, (HMENU)ID_DELETE, NULL, NULL);
        CreateWindowA("BUTTON", "Min (blink)", WS_CHILD | WS_VISIBLE,
            310, 18, 95, 28, hwnd, (HMENU)ID_MIN, NULL, NULL);
        CreateWindowA("BUTTON", "Max (blink)", WS_CHILD | WS_VISIBLE,
            410, 18, 95, 28, hwnd, (HMENU)ID_MAX, NULL, NULL);
        CreateWindowA("BUTTON", "Predecessor", WS_CHILD | WS_VISIBLE,
            510, 18, 100, 28, hwnd, (HMENU)ID_PRED, NULL, NULL);
        CreateWindowA("BUTTON", "Successor", WS_CHILD | WS_VISIBLE,
            615, 18, 90, 28, hwnd, (HMENU)ID_SUCC, NULL, NULL);
        CreateWindowA("BUTTON", "Clear", WS_CHILD | WS_VISIBLE,
            710, 18, 65, 28, hwnd, (HMENU)ID_CLEAR, NULL, NULL);

        hOutput = CreateWindowA("STATIC", "Enter a number, then choose an operation.",
            WS_CHILD | WS_VISIBLE,
            20, 58, 750, 28, hwnd, NULL, NULL, NULL);

        SetTimer(hwnd, 1, 450, NULL);
        break;

    case WM_TIMER:
        if (highlightedNode != NULL) {
            blinkOn = !blinkOn;
            InvalidateRect(hwnd, NULL, TRUE);
        }
        break;

    case WM_COMMAND: {
        int value;
        switch (LOWORD(wp)) {
        case ID_INSERT:
            if (readInput(value)) {
                root = insertNode(root, value);
                highlightedNode = NULL;
                putMessage("Inserted (duplicate values are ignored).");
                refreshWindow(hwnd);
            }
            break;

        case ID_DELETE:
            if (readInput(value)) {
                if (searchNode(root, value) == NULL) {
                    putMessage("This value is not in the tree.");
                } else {
                    root = deleteNode(root, value);
                    highlightedNode = NULL;
                    putMessage("Node deleted.");
                    refreshWindow(hwnd);
                }
            }
            break;

        case ID_MIN: {
            highlightedNode = findMin(root);
            blinkOn = true;
            if (highlightedNode == NULL) putMessage("Tree is empty.");
            else {
                putMessage("Minimum value is highlighted and blinking.");
                refreshWindow(hwnd);
            }
            break;
        }

        case ID_MAX: {
            highlightedNode = findMax(root);
            blinkOn = true;
            if (highlightedNode == NULL) putMessage("Tree is empty.");
            else {
                putMessage("Maximum value is highlighted and blinking.");
                refreshWindow(hwnd);
            }
            break;
        }

        case ID_PRED:
            if (readInput(value)) {
                Node* p = predecessor(value);
                if (p == NULL) putMessage("No predecessor (there is no smaller value).");
                else putMessage("Predecessor of " + to_string(value) +
                                " is " + to_string(p->data));
            }
            break;

        case ID_SUCC:
            if (readInput(value)) {
                Node* s = successor(value);
                if (s == NULL) putMessage("No successor (there is no larger value).");
                else putMessage("Successor of " + to_string(value) +
                                " is " + to_string(s->data));
            }
            break;

        case ID_CLEAR:
            deleteTree(root);
            root = NULL;
            highlightedNode = NULL;
            putMessage("Tree cleared.");
            refreshWindow(hwnd);
            break;
        }
        break;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT area;
        GetClientRect(hwnd, &area);
        drawTree(hdc, area);
        EndPaint(hwnd, &ps);
        break;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        deleteTree(root);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const char CLASS_NAME[] = "SimpleBSTWindow";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        CLASS_NAME,
        "Binary Search Tree - Data Structures Assignment",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 820, 650,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
