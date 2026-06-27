#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <map>

using namespace std;

class Student {
private:
    string studentId;
    string name;
    double chinese;
    double math;
    double english;
    double total;

    void calculateTotal() {
        total = chinese + math + english;
    }

public:
    Student() : chinese(0), math(0), english(0), total(0) {}

    Student(const string& id, const string& n, double c, double m, double e)
        : studentId(id), name(n), chinese(c), math(m), english(e) {
        calculateTotal();
    }

    string getStudentId() const { return studentId; }
    string getName() const { return name; }
    double getChinese() const { return chinese; }
    double getMath() const { return math; }
    double getEnglish() const { return english; }
    double getTotal() const { return total; }
    double getAverage() const { return total / 3.0; }

    void setStudentId(const string& id) { studentId = id; }
    void setName(const string& n) { name = n; }
    void setChinese(double c) { chinese = c; calculateTotal(); }
    void setMath(double m) { math = m; calculateTotal(); }
    void setEnglish(double e) { english = e; calculateTotal(); }

    string getGradeLevel() const {
        double avg = getAverage();
        if (avg >= 90) return "优秀";
        if (avg >= 80) return "良好";
        if (avg >= 70) return "中等";
        if (avg >= 60) return "及格";
        return "不及格";
    }

    friend ostream& operator<<(ostream& out, const Student& s) {
        out << s.studentId << "," << s.name << "," << s.chinese << ","
           << s.math << "," << s.english << "," << s.total;
        return out;
    }

    friend istream& operator>>(istream& in, Student& s) {
        string line;
        if (!getline(in, line)) return in;
        stringstream ss(line);
        string token;
        getline(ss, s.studentId, ',');
        getline(ss, s.name, ',');
        getline(ss, token, ','); s.chinese = stod(token);
        getline(ss, token, ','); s.math = stod(token);
        getline(ss, token, ','); s.english = stod(token);
        getline(ss, token, ','); s.total = stod(token);
        return in;
    }

    void display() const {
        cout << left << setw(12) << studentId
             << setw(12) << name
             << setw(10) << fixed << setprecision(1) << chinese
             << setw(10) << math
             << setw(10) << english
             << setw(10) << total
             << setw(10) << getAverage()
             << setw(10) << getGradeLevel() << endl;
    }

    void displayDetail() const {
        cout << "学号: " << studentId << endl;
        cout << "姓名: " << name << endl;
        cout << "语文: " << chinese << endl;
        cout << "数学: " << math << endl;
        cout << "英语: " << english << endl;
        cout << "总分: " << total << endl;
        cout << "平均分: " << getAverage() << endl;
        cout << "等级: " << getGradeLevel() << endl;
    }
};

class GradeSystem {
private:
    vector<Student> students;
    string filename;

    bool isValidScore(double score) const {
        return score >= 0 && score <= 100;
    }

    bool isValidStudentId(const string& id) const {
        return !id.empty() && id.length() <= 20;
    }

    bool confirmAction(const string& message) const {
        char c;
        cout << message << " (y/n): ";
        cin >> c;
        return c == 'y' || c == 'Y';
    }

public:
    GradeSystem(const string& fname = "students.csv") : filename(fname) {
        loadFromFile();
    }

    ~GradeSystem() {
        saveToFile();
    }

    void addStudent() {
        string id, name;
        double c, m, e;
        cout << "请输入学号: ";
        cin.ignore();
        getline(cin, id);
        if (!isValidStudentId(id)) {
            cout << "学号无效！" << endl;
            return;
        }
        cout << "请输入姓名: ";
        getline(cin, name);
        cout << "请输入语文成绩: ";
        cin >> c;
        if (!isValidScore(c)) {
            cout << "成绩无效！" << endl;
            return;
        }
        cout << "请输入数学成绩: ";
        cin >> m;
        if (!isValidScore(m)) {
            cout << "成绩无效！" << endl;
            return;
        }
        cout << "请输入英语成绩: ";
        cin >> e;
        if (!isValidScore(e)) {
            cout << "成绩无效！" << endl;
            return;
        }

        students.push_back(Student(id, name, c, m, e));
        cout << "添加成功！" << endl;
    }

    void addSampleData() {
        students.push_back(Student("2021001", "张三", 85, 90, 78));
        students.push_back(Student("2021002", "李四", 92, 88, 95));
        students.push_back(Student("2021003", "王五", 76, 82, 80));
        students.push_back(Student("2021004", "赵六", 88, 91, 85));
        students.push_back(Student("2021005", "孙七", 65, 70, 68));
        cout << "已添加5条示例数据！" << endl;
    }

    void deleteStudent() {
        string id;
        cout << "请输入要删除的学号: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(students.begin(), students.end(),
            [&id](const Student& s) { return s.getStudentId() == id; });

        if (it != students.end()) {
            if (confirmAction("确认删除？")) {
                students.erase(it);
                cout << "删除成功！" << endl;
            }
        } else {
            cout << "未找到该学生！" << endl;
        }
    }

    void modifyStudent() {
        string id;
        cout << "请输入要修改的学号: ";
        cin.ignore();
        getline(cin, id);

        for (auto& s : students) {
            if (s.getStudentId() == id) {
                double score;
                cout << "当前信息：" << endl;
                s.displayDetail();
                cout << "请输入新语文成绩(-1保留): ";
                cin >> score;
                if (score != -1) {
                    if (isValidScore(score)) s.setChinese(score);
                    else cout << "成绩无效，未修改。" << endl;
                }
                cout << "请输入新数学成绩(-1保留): ";
                cin >> score;
                if (score != -1) {
                    if (isValidScore(score)) s.setMath(score);
                    else cout << "成绩无效，未修改。" << endl;
                }
                cout << "请输入新英语成绩(-1保留): ";
                cin >> score;
                if (score != -1) {
                    if (isValidScore(score)) s.setEnglish(score);
                    else cout << "成绩无效，未修改。" << endl;
                }
                cout << "修改成功！" << endl;
                return;
            }
        }
        cout << "未找到该学生！" << endl;
    }

    void queryByName() const {
        string name;
        cout << "请输入要查询的姓名: ";
        cin.ignore();
        getline(cin, name);

        bool found = false;
        for (const auto& s : students) {
            if (s.getName() == name) {
                s.displayDetail();
                found = true;
            }
        }
        if (!found) cout << "未找到该学生！" << endl;
    }

    void queryByStudentId() const {
        string id;
        cout << "请输入要查询的学号: ";
        cin.ignore();
        getline(cin, id);

        for (const auto& s : students) {
            if (s.getStudentId() == id) {
                s.displayDetail();
                return;
            }
        }
        cout << "未找到该学生！" << endl;
    }

    void queryByGradeLevel() const {
        string level;
        cout << "请输入要查询的等级(优秀/良好/中等/及格/不及格): ";
        cin.ignore();
        getline(cin, level);

        bool found = false;
        for (const auto& s : students) {
            if (s.getGradeLevel() == level) {
                s.display();
                found = true;
            }
        }
        if (!found) cout << "未找到该等级学生！" << endl;
    }

    void sortByStudentId() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) { return a.getStudentId() < b.getStudentId(); });
        cout << "已按学号排序！" << endl;
    }

    void sortByTotal() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) { return a.getTotal() > b.getTotal(); });
        cout << "已按总成绩降序排序！" << endl;
    }

    void sortByName() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) { return a.getName() < b.getName(); });
        cout << "已按姓名排序！" << endl;
    }

    void sortByAverage() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) { return a.getAverage() > b.getAverage(); });
        cout << "已按平均分降序排序！" << endl;
    }

    void displayAll() const {
        if (students.empty()) {
            cout << "暂无学生成绩！" << endl;
            return;
        }
        cout << left << setw(12) << "学号" << setw(12) << "姓名"
             << setw(10) << "语文" << setw(10) << "数学"
             << setw(10) << "英语" << setw(10) << "总分"
             << setw(10) << "平均分" << setw(10) << "等级" << endl;
        cout << string(84, '-') << endl;
        for (const auto& s : students) {
            s.display();
        }
    }

    void statistics() const {
        if (students.empty()) {
            cout << "暂无学生成绩！" << endl;
            return;
        }
        map<string, int> levelCount;
        double totalChinese = 0, totalMath = 0, totalEnglish = 0;
        double maxTotal = students[0].getTotal();
        double minTotal = students[0].getTotal();

        for (const auto& s : students) {
            levelCount[s.getGradeLevel()]++;
            totalChinese += s.getChinese();
            totalMath += s.getMath();
            totalEnglish += s.getEnglish();
            maxTotal = max(maxTotal, s.getTotal());
            minTotal = min(minTotal, s.getTotal());
        }

        cout << "\n成绩统计：" << endl;
        cout << "总人数: " << students.size() << endl;
        cout << "语文平均分: " << totalChinese / students.size() << endl;
        cout << "数学平均分: " << totalMath / students.size() << endl;
        cout << "英语平均分: " << totalEnglish / students.size() << endl;
        cout << "最高总分: " << maxTotal << endl;
        cout << "最低总分: " << minTotal << endl;
        cout << "等级分布：" << endl;
        for (const auto& pair : levelCount) {
            cout << "  " << pair.first << ": " << pair.second << "人" << endl;
        }
    }

    void exportToCSV() const {
        string exportName;
        cout << "请输入导出文件名: ";
        cin.ignore();
        getline(cin, exportName);
        ofstream out(exportName);
        if (!out) {
            cout << "导出失败！" << endl;
            return;
        }
        out << "学号,姓名,语文,数学,英语,总分,平均分,等级" << endl;
        for (const auto& s : students) {
            out << s.getStudentId() << "," << s.getName() << ","
               << s.getChinese() << "," << s.getMath() << ","
               << s.getEnglish() << "," << s.getTotal() << ","
               << s.getAverage() << "," << s.getGradeLevel() << endl;
        }
        out.close();
        cout << "导出成功！" << endl;
    }

    void importFromCSV() {
        string importName;
        cout << "请输入导入文件名: ";
        cin.ignore();
        getline(cin, importName);
        ifstream in(importName);
        if (!in) {
            cout << "导入失败！" << endl;
            return;
        }
        string header;
        getline(in, header);
        int count = 0;
        Student s;
        while (in >> s) {
            students.push_back(s);
            count++;
        }
        in.close();
        cout << "导入成功！共导入 " << count << " 条记录。" << endl;
    }

    void backup() const {
        string backupName = filename + ".bak";
        ofstream out(backupName);
        if (!out) {
            cout << "备份失败！" << endl;
            return;
        }
        out << "学号,姓名,语文,数学,英语,总分" << endl;
        for (const auto& s : students) {
            out << s << endl;
        }
        out.close();
        cout << "备份成功！" << endl;
    }

    void clearAll() {
        if (confirmAction("确认清空所有成绩？")) {
            students.clear();
            cout << "已清空！" << endl;
        }
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out) {
            cout << "保存文件失败！" << endl;
            return;
        }
        out << "学号,姓名,语文,数学,英语,总分" << endl;
        for (const auto& s : students) {
            out << s << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return;
        students.clear();
        string header;
        getline(in, header);
        Student s;
        while (in >> s) {
            students.push_back(s);
        }
        in.close();
    }
};

bool login() {
    string username, password;
    int attempts = 3;
    while (attempts > 0) {
        cout << "\n======== 班级学生成绩管理系统 ========" << endl;
        cout << "请输入用户名: ";
        cin >> username;
        cout << "请输入密码: ";
        cin >> password;

        if (username == "admin" && password == "123456") {
            cout << "登录成功！" << endl;
            return true;
        } else {
            attempts--;
            cout << "用户名或密码错误！还剩 " << attempts << " 次机会。" << endl;
        }
    }
    return false;
}

void showMenu() {
    cout << "\n======== 班级学生成绩管理程序 ========" << endl;
    cout << "1. 添加学生成绩" << endl;
    cout << "2. 删除学生成绩" << endl;
    cout << "3. 修改学生成绩" << endl;
    cout << "4. 按姓名查询" << endl;
    cout << "5. 按学号查询" << endl;
    cout << "6. 按等级查询" << endl;
    cout << "7. 按学号排序" << endl;
    cout << "8. 按总成绩排序" << endl;
    cout << "9. 按姓名排序" << endl;
    cout << "10. 按平均分排序" << endl;
    cout << "11. 显示所有成绩" << endl;
    cout << "12. 成绩统计" << endl;
    cout << "13. 导出CSV" << endl;
    cout << "14. 导入CSV" << endl;
    cout << "15. 备份数据" << endl;
    cout << "16. 添加示例数据" << endl;
    cout << "17. 清空数据" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=====================================" << endl;
    cout << "请选择操作: ";
}

int main() {
    if (!login()) {
        return 0;
    }

    GradeSystem system;
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: system.addStudent(); break;
            case 2: system.deleteStudent(); break;
            case 3: system.modifyStudent(); break;
            case 4: system.queryByName(); break;
            case 5: system.queryByStudentId(); break;
            case 6: system.queryByGradeLevel(); break;
            case 7: system.sortByStudentId(); break;
            case 8: system.sortByTotal(); break;
            case 9: system.sortByName(); break;
            case 10: system.sortByAverage(); break;
            case 11: system.displayAll(); break;
            case 12: system.statistics(); break;
            case 13: system.exportToCSV(); break;
            case 14: system.importFromCSV(); break;
            case 15: system.backup(); break;
            case 16: system.addSampleData(); break;
            case 17: system.clearAll(); break;
            case 0: cout << "感谢使用，再见！" << endl; break;
            default: cout << "无效选择，请重新输入！" << endl;
        }
    } while (choice != 0);

    return 0;
}
