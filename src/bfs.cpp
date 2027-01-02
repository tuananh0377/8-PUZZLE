#include<iostream>
#include<fstream>
#include<string>
#include<chrono>   // [MOI] do thoi gian

using namespace std;

const int N = 362880;

int fact[10];
int parentNode[N];
char moveFrom[N];
int q[N];
int start[9];
int goal[9];

// Khoi tao giai thua
void initFact() {
    fact[0] = 1;
    for (int i = 1; i <= 9; i++)
        fact[i] = fact[i - 1] * i;
}

// Ma hoa trang thai
int encode(int a[]) {
    int code = 0;
    for (int i = 0; i < 9; i++) {
        int cnt = 0;
        for (int j = i + 1; j < 9; j++) {
            if (a[j] < a[i])
                cnt++;
        }
        code += cnt * fact[8 - i];
    }
    return code;
}

// Giai ma trang thai
void decode(int code, int a[]) {
    int used[9] = {0};
    for (int i = 0; i < 9; i++) {
        int k = code / fact[8 - i];
        code %= fact[8 - i];
        for (int j = 0; j < 9; j++) {
            if (!used[j]) {
                if (k == 0) {
                    a[i] = j;
                    used[j] = 1;
                    break;
                }
                k--;
            }
        }
    }
}

// Dem so nghich the
int inversion(int a[]) {
    int cnt = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (a[i] != 0 && a[j] != 0 && a[i] > a[j])
                cnt++;
        }
    }
    return cnt;
}

// Khoi tao trang thai dich
void initGoal() {
    int temp[9] = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    for (int i = 0; i < 9; i++)
        goal[i] = temp[i];
}

// [SUA] Doc va kiem tra du lieu (tu ban phim hoac tu tep)
bool readPuzzle(istream &in) {
    int used[9] = {0};
    for (int i = 0; i < 9; i++) {
        if (!(in >> start[i])) {
            cout << "Loi: thieu so hoac co ky tu khong phai so\n";
            return false;
        }
        if (start[i] < 0 || start[i] > 8) {
            cout << "Loi: gia tri " << start[i] << " nam ngoai 0..8\n";
            return false;
        }
        if (used[start[i]]) {
            cout << "Loi: gia tri " << start[i] << " bi trung\n";
            return false;
        }
        used[start[i]] = 1;
    }
    return true;
}

// In puzzle
void printBoard(int a[]) {
    for (int i = 0; i < 9; i++) {
        cout << a[i] << " ";
        if (i % 3 == 2)
            cout << endl;
    }
}

// [THEM] Di chuyen o trong theo huong d; tra ve false neu ra ngoai ban
bool moveBlank(int a[], char d) {
    int pos = 0;
    while (a[pos] != 0)
        pos++;
    int x = pos / 3;
    int y = pos % 3;
    if (d == 'u') x--;
    else if (d == 'd') x++;
    else if (d == 'l') y--;
    else if (d == 'r') y++;
    else return false;
    if (x < 0 || x >= 3 || y < 0 || y >= 3)
        return false;
    a[pos] = a[x * 3 + y];
    a[x * 3 + y] = 0;
    return true;
}

// Thuat toan BFS
bool BFS(int &finishCode, int &numNode) {
    int front = 0;
    int rear = 0;
    int startCode = encode(start);
    int goalCode = encode(goal);
    for (int i = 0; i < N; i++)
        parentNode[i] = -1;
    parentNode[startCode] = startCode;
    q[rear++] = startCode;
    char direction[4] = {'u', 'd', 'l', 'r'};
    numNode = 0;
    while (front < rear) {
        int code = q[front++];
        if (code == goalCode) {
            finishCode = code;
            return true;
        }
        numNode++; // [MOI] chi dem trang thai duoc mo rong (khong tinh dich)
        int a[9];
        decode(code, a);
        for (int k = 0; k < 4; k++) {
            int b[9];
            for (int i = 0; i < 9; i++)
                b[i] = a[i];
            if (!moveBlank(b, direction[k]))
                continue;
            int nextCode = encode(b);
            if (parentNode[nextCode] != -1)
                continue;
            parentNode[nextCode] = code;
            moveFrom[nextCode] = direction[k];
            q[rear++] = nextCode;
        }
    }
    return false;
}

// [SUA] Truy vet thanh chuoi huong di theo dung thu tu
string getPath(int finishCode) {
    string path = "";
    int cur = finishCode;
    while (parentNode[cur] != cur) {
        path = moveFrom[cur] + path;
        cur = parentNode[cur];
    }
    return path;
}

// [THEM] Di lai tu dau de kiem tra loi giai
bool verifyPath(const string &path) {
    int a[9];
    for (int i = 0; i < 9; i++)
        a[i] = start[i];
    for (size_t i = 0; i < path.size(); i++)
        if (!moveBlank(a, path[i]))
            return false;
    return encode(a) == encode(goal);
}

// [SUA] In tung buoc kem ban co trung gian
void printResult(const string &path) {
    int a[9];
    for (int i = 0; i < 9; i++)
        a[i] = start[i];
    cout << "Chuoi huong di cua o trong: " << path << endl; // [MOI]
    for (size_t i = 0; i < path.size(); i++) {
        moveBlank(a, path[i]);
        cout << "\nBuoc " << i + 1 << ": ";
        if (path[i] == 'u')
            cout << "Di chuyen len tren\n";
        else if (path[i] == 'd')
            cout << "Di chuyen xuong duoi\n";
        else if (path[i] == 'l')
            cout << "Di chuyen sang trai\n";
        else
            cout << "Di chuyen sang phai\n";
        printBoard(a);
    }
    cout << "\nSO BUOC DI = " << path.size() << endl;
}

int main(int argc, char *argv[]) {
    initFact();
    initGoal();

    // [THEM] Co ten tep thi doc tep, khong thi nhap tay
    if (argc > 1) {
        ifstream file(argv[1]);
        if (!file) {
            cout << "Loi: khong mo duoc tep " << argv[1] << endl;
            return 1;
        }
        if (!readPuzzle(file))
            return 1;
        string extra; // [MOI] tep khong duoc co gi sau 9 so
        if (file >> extra) {
            cout << "Loi: tep co nhieu hon 9 gia tri\n";
            return 1;
        }
    } else {
        cout << "Nhap puzzle 3x3:\n";
        if (!readPuzzle(cin))
            return 1;
        string rest; // [MOI] phan con lai cua dong vua nhap
        getline(cin, rest);
        if (rest.find_first_not_of(" \t\r") != string::npos) {
            cout << "Loi: nhap nhieu hon 9 gia tri\n";
            return 1;
        }
    }

    cout << "\nTRANG THAI BAN DAU:\n";
    printBoard(start);

    // [THEM] Da o dich
    if (encode(start) == encode(goal)) {
        cout << "\nBan co da o trang thai dich.\nSO BUOC DI = 0\n";
        return 0;
    }

    if (inversion(start) % 2 != 0) {
        cout << "\nPuzzle khong co loi giai!\n";
        return 0;
    }

    int finishCode;
    int numNode;
    auto t1 = chrono::steady_clock::now(); // [MOI]
    bool found = BFS(finishCode, numNode);
    auto t2 = chrono::steady_clock::now();
    if (found) {
        cout << "\nTHUAT TOAN BFS\n";
        string path = getPath(finishCode);
        printResult(path);
        cout << "SO TRANG THAI DA MO RONG = " << numNode << endl;
        cout << "THOI GIAN = " << chrono::duration<double, milli>(t2 - t1).count() << " ms" << endl;
        cout << "KIEM TRA LOI GIAI: " << (verifyPath(path) ? "DUNG" : "SAI") << endl;
    } else {
        cout << "\nKhong tim thay loi giai!\n";
    }
    return 0;
}
