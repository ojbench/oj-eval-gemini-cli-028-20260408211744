#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <vector>

using namespace std;

struct Student {
    string name;
    char gender;
    int cls;
    int scores[9];
    int avg_score;
    int rank;

    void calc_avg() {
        int sum = 0;
        for (int i = 0; i < 9; ++i) sum += scores[i];
        avg_score = sum / 9;
    }
};

struct StudentPtrCompare {
    bool operator()(const Student* a, const Student* b) const {
        if (a->avg_score != b->avg_score) return a->avg_score > b->avg_score;
        for (int i = 0; i < 9; ++i) {
            if (a->scores[i] != b->scores[i]) return a->scores[i] > b->scores[i];
        }
        return a->name < b->name;
    }
};

unordered_map<string, Student> students;
set<Student*, StudentPtrCompare> current_ranking;
vector<Student*> leaderboard;
bool started = false;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string op;
    while (cin >> op) {
        if (op == "ADD") {
            string name;
            char gender;
            int cls;
            int scores[9];
            cin >> name >> gender >> cls;
            for (int i = 0; i < 9; ++i) cin >> scores[i];

            if (started) {
                cout << "[Error]Cannot add student now.\n";
            } else if (students.count(name)) {
                cout << "[Error]Add failed.\n";
            } else {
                Student s;
                s.name = name;
                s.gender = gender;
                s.cls = cls;
                for (int i = 0; i < 9; ++i) s.scores[i] = scores[i];
                s.calc_avg();
                s.rank = 0;
                students[name] = s;
            }
        } else if (op == "START") {
            started = true;
            for (auto& pair : students) {
                current_ranking.insert(&pair.second);
            }
            leaderboard.clear();
            int rank = 1;
            for (Student* s : current_ranking) {
                leaderboard.push_back(s);
                s->rank = rank++;
            }
        } else if (op == "UPDATE") {
            string name;
            int code, score;
            cin >> name >> code >> score;
            auto it = students.find(name);
            if (it == students.end()) {
                cout << "[Error]Update failed.\n";
            } else {
                Student* s = &it->second;
                current_ranking.erase(s);
                s->scores[code] = score;
                s->calc_avg();
                current_ranking.insert(s);
            }
        } else if (op == "FLUSH") {
            leaderboard.clear();
            int rank = 1;
            for (Student* s : current_ranking) {
                leaderboard.push_back(s);
                s->rank = rank++;
            }
        } else if (op == "PRINTLIST") {
            for (size_t i = 0; i < leaderboard.size(); ++i) {
                Student* s = leaderboard[i];
                cout << (i + 1) << " " << s->name << " " 
                     << (s->gender == 'M' ? "male" : "female") << " " 
                     << s->cls << " " << s->avg_score << "\n";
            }
        } else if (op == "QUERY") {
            string name;
            cin >> name;
            auto it = students.find(name);
            if (it == students.end()) {
                cout << "[Error]Query failed.\n";
            } else {
                cout << "STUDENT " << name << " NOW AT RANKING " << it->second.rank << "\n";
            }
        } else if (op == "END") {
            break;
        }
    }
    return 0;
}
