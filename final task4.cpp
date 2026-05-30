#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;
const int MAX_RECORDS = 100;
const string DATA_FILE = "complexity_records.txt";
struct CodeRecord {
    int    id;
    string programName;
    string language;
    int    totalLines;
    int    codeLines;       // non-blank, non-comment
    int    commentLines;
    int    blankLines;
    int    functionCount;
    int    loopCount;       // for, while, do-while
    int    conditionCount;  // if, else if, switch
    int    nestingDepth;
    double cyclomaticComplexity;
    double maintainabilityIndex;
    string complexityGrade; // A, B, C, D, F
};
CodeRecord records[MAX_RECORDS];
int recordCount = 0;
int nextId = 1;
void clearScreen() {
    cout << "\n" << string(60, '=') << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "  CODE COMPLEXITY ANALYZER  |  " << title << "\n";
    cout << string(60, '=') << "\n\n";
}

void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore();
    cin.get();
}
double calculateCyclomatic(int loops, int conditions, int functions) {
    return (double)(loops + conditions + functions + 1);
}
double calculateMaintainability(int codeLines, double cyclomatic, int commentLines) {
    if (codeLines <= 0) return 0;
    double loc    = log((double)codeLines);
    double cc     = cyclomatic;
    double cmRatio = (commentLines > 0) ? (double)commentLines / (codeLines + commentLines) : 0;
    double mi = 171.0 - 5.2 * loc - 0.23 * cc - 16.2 * loc + (50.0 * sin(sqrt(2.4 * cmRatio)));
    if (mi < 0)   mi = 0;
    if (mi > 100) mi = 100;
    return mi;
}
string getGrade(double mi) {
    if (mi >= 85) return "A";
    if (mi >= 70) return "B";
    if (mi >= 50) return "C";
    if (mi >= 25) return "D";
    return "F";
}

string gradeDescription(const string& grade) {
    if (grade == "A") return "Excellent - Highly Maintainable";
    if (grade == "B") return "Good - Maintainable";
    if (grade == "C") return "Moderate - Needs Refactoring";
    if (grade == "D") return "Poor - Hard to Maintain";
    return "Critical - Immediate Refactoring Needed";
}

void saveToFile() {
    ofstream file(DATA_FILE);
    if (!file) {
        cout << "  [ERROR] Could not save to file.\n";
        return;
    }
    file << nextId << "\n" << recordCount << "\n";
    for (int i = 0; i < recordCount; i++) {
        CodeRecord& r = records[i];
        file << r.id           << "\n"
             << r.programName  << "\n"
             << r.language     << "\n"
             << r.totalLines   << "\n"
             << r.codeLines    << "\n"
             << r.commentLines << "\n"
             << r.blankLines   << "\n"
             << r.functionCount  << "\n"
             << r.loopCount      << "\n"
             << r.conditionCount << "\n"
             << r.nestingDepth   << "\n"
             << r.cyclomaticComplexity  << "\n"
             << r.maintainabilityIndex  << "\n"
             << r.complexityGrade       << "\n";
    }
    file.close();
    cout << "  [OK] Data saved to '" << DATA_FILE << "'.\n";
}
void loadFromFile() {
    ifstream file(DATA_FILE);
    if (!file) return; // No file yet, fresh start
    file >> nextId >> recordCount;
    file.ignore();
    for (int i = 0; i < recordCount; i++) {
        CodeRecord& r = records[i];
        file >> r.id;           file.ignore();
        getline(file, r.programName);
        getline(file, r.language);
        file >> r.totalLines >> r.codeLines >> r.commentLines
             >> r.blankLines >> r.functionCount >> r.loopCount
             >> r.conditionCount >> r.nestingDepth
             >> r.cyclomaticComplexity >> r.maintainabilityIndex;
        file.ignore();
        getline(file, r.complexityGrade);
    }
    file.close();
}
void displayRecord(const CodeRecord& r) {
    cout << "  " << string(54, '-') << "\n";
    cout << "  ID            : " << r.id           << "\n";
    cout << "  Program Name  : " << r.programName  << "\n";
    cout << "  Language      : " << r.language     << "\n";
    cout << "  " << string(54, '-') << "\n";
    cout << "  Total Lines   : " << r.totalLines   << "\n";
    cout << "  Code Lines    : " << r.codeLines    << "\n";
    cout << "  Comment Lines : " << r.commentLines << "\n";
    cout << "  Blank Lines   : " << r.blankLines   << "\n";
    cout << "  Functions     : " << r.functionCount   << "\n";
    cout << "  Loops         : " << r.loopCount       << "\n";
    cout << "  Conditions    : " << r.conditionCount  << "\n";
    cout << "  Max Nesting   : " << r.nestingDepth    << "\n";
    cout << "  " << string(54, '-') << "\n";
    cout << fixed << setprecision(2);
    cout << "  Cyclomatic CC : " << r.cyclomaticComplexity  << "\n";
    cout << "  Maintainability Index : " << r.maintainabilityIndex << " / 100\n";
    cout << "  Grade         : " << r.complexityGrade
         << "  (" << gradeDescription(r.complexityGrade) << ")\n";
    cout << "  " << string(54, '-') << "\n";
}
void addRecord() {
    printHeader("ADD NEW ANALYSIS");

    if (recordCount >= MAX_RECORDS) {
        cout << "  [ERROR] Storage full!\n";
        pauseScreen(); return;
    }

    CodeRecord r;
    r.id = nextId++;

    cout << "  Program Name  : "; cin.ignore(); getline(cin, r.programName);
    cout << "  Language (C++/Python/Java/etc): "; getline(cin, r.language);
    cout << "\n  --- Enter Metrics ---\n";
    cout << "  Total Lines of Code : "; cin >> r.totalLines;
    cout << "  Code Lines (no comments/blanks): "; cin >> r.codeLines;
    cout << "  Comment Lines       : "; cin >> r.commentLines;
    cout << "  Blank Lines         : "; cin >> r.blankLines;
    cout << "  Number of Functions : "; cin >> r.functionCount;
    cout << "  Number of Loops     : "; cin >> r.loopCount;
    cout << "  Number of Conditions: "; cin >> r.conditionCount;
    cout << "  Max Nesting Depth   : "; cin >> r.nestingDepth;

    // Auto-calculate
    r.cyclomaticComplexity   = calculateCyclomatic(r.loopCount, r.conditionCount, r.functionCount);
    r.maintainabilityIndex   = calculateMaintainability(r.codeLines, r.cyclomaticComplexity, r.commentLines);
    r.complexityGrade        = getGrade(r.maintainabilityIndex);

    records[recordCount++] = r;

    cout << "\n  ?  Analysis complete!\n";
    displayRecord(r);
    saveToFile();
    pauseScreen();
}
void displayAll() {
    printHeader("ALL RECORDS");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }
    cout << left
         << setw(5)  << "ID"
         << setw(22) << "Program Name"
         << setw(10) << "Language"
         << setw(8)  << "Lines"
         << setw(10) << "CC Score"
         << setw(8)  << "MI"
         << setw(6)  << "Grade"
         << "\n";
    cout << string(70, '-') << "\n";

    for (int i = 0; i < recordCount; i++) {
        CodeRecord& r = records[i];
        cout << fixed << setprecision(1)
             << left
             << setw(5)  << r.id
             << setw(22) << r.programName.substr(0,20)
             << setw(10) << r.language.substr(0,8)
             << setw(8)  << r.totalLines
             << setw(10) << r.cyclomaticComplexity
             << setw(8)  << r.maintainabilityIndex
             << setw(6)  << r.complexityGrade
             << "\n";
    }
    pauseScreen();
}
void searchRecord() {
    printHeader("SEARCH RECORD");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }

    cout << "  Search by:\n";
    cout << "  1. ID\n";
    cout << "  2. Program Name\n";
    cout << "  Choice: ";
    int choice; cin >> choice;

    bool found = false;

    if (choice == 1) {
        cout << "  Enter ID: ";
        int sid; cin >> sid;
        for (int i = 0; i < recordCount; i++) {
            if (records[i].id == sid) {
                displayRecord(records[i]);
                found = true; break;
            }
        }
    } else {
        cout << "  Enter Program Name: ";
        string name; cin.ignore(); getline(cin, name);
        for (int i = 0; i < recordCount; i++) {
            if (records[i].programName == name) {
                displayRecord(records[i]);
                found = true;
            }
        }
    }

    if (!found) cout << "  [!] No matching record found.\n";
    pauseScreen();
}
void updateRecord() {
    printHeader("UPDATE RECORD");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }

    cout << "  Enter ID to update: ";
    int uid; cin >> uid;

    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == uid) {
            cout << "  Current record:\n";
            displayRecord(records[i]);

            cout << "\n  Enter new metrics:\n";
            cout << "  Total Lines   : "; cin >> records[i].totalLines;
            cout << "  Code Lines    : "; cin >> records[i].codeLines;
            cout << "  Comment Lines : "; cin >> records[i].commentLines;
            cout << "  Blank Lines   : "; cin >> records[i].blankLines;
            cout << "  Functions     : "; cin >> records[i].functionCount;
            cout << "  Loops         : "; cin >> records[i].loopCount;
            cout << "  Conditions    : "; cin >> records[i].conditionCount;
            cout << "  Nesting Depth : "; cin >> records[i].nestingDepth;
            records[i].cyclomaticComplexity = calculateCyclomatic(
                records[i].loopCount, records[i].conditionCount, records[i].functionCount);
            records[i].maintainabilityIndex = calculateMaintainability(
                records[i].codeLines, records[i].cyclomaticComplexity, records[i].commentLines);
            records[i].complexityGrade = getGrade(records[i].maintainabilityIndex);

            cout << "\n  ?  Updated successfully!\n";
            displayRecord(records[i]);
            saveToFile();
            pauseScreen();
            return;
        }
    }
    cout << "  [!] ID not found.\n";
    pauseScreen();
}
void deleteRecord() {
    printHeader("DELETE RECORD");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }

    cout << "  Enter ID to delete: ";
    int did; cin >> did;

    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == did) {
            cout << "  Deleting: " << records[i].programName << "\n";
            cout << "  Confirm? (y/n): ";
            char ch; cin >> ch;
            if (ch == 'y' || ch == 'Y') {
                for (int j = i; j < recordCount - 1; j++)
                    records[j] = records[j + 1];
                recordCount--;
                saveToFile();
                cout << "  ?  Record deleted.\n";
            } else {
                cout << "  Cancelled.\n";
            }
            pauseScreen();
            return;
        }
    }
    cout << "  [!] ID not found.\n";
    pauseScreen();
}
void compareRecords() {
    printHeader("COMPARE TWO PROGRAMS");

    if (recordCount < 2) {
        cout << "  Need at least 2 records to compare.\n";
        pauseScreen(); return;
    }

    cout << "  Enter first ID : "; int id1; cin >> id1;
    cout << "  Enter second ID: "; int id2; cin >> id2;

    CodeRecord *r1 = nullptr, *r2 = nullptr;
    for (int i = 0; i < recordCount; i++) {
        if (records[i].id == id1) r1 = &records[i];
        if (records[i].id == id2) r2 = &records[i];
    }

    if (!r1 || !r2) {
        cout << "  [!] One or both IDs not found.\n";
        pauseScreen(); return;
    }

    cout << "\n" << left
         << setw(30) << "Metric"
         << setw(20) << r1->programName.substr(0,18)
         << setw(20) << r2->programName.substr(0,18) << "\n";
    cout << string(70, '-') << "\n";

    auto row = [](const string& label, auto v1, auto v2) {
        cout << fixed << setprecision(2)
             << left << setw(30) << label
             << setw(20) << v1
             << setw(20) << v2 << "\n";
    };

    row("Total Lines",        r1->totalLines,       r2->totalLines);
    row("Code Lines",         r1->codeLines,        r2->codeLines);
    row("Comment Lines",      r1->commentLines,     r2->commentLines);
    row("Functions",          r1->functionCount,    r2->functionCount);
    row("Loops",              r1->loopCount,        r2->loopCount);
    row("Conditions",         r1->conditionCount,   r2->conditionCount);
    row("Nesting Depth",      r1->nestingDepth,     r2->nestingDepth);
    row("Cyclomatic CC",      r1->cyclomaticComplexity, r2->cyclomaticComplexity);
    row("Maintainability MI", r1->maintainabilityIndex, r2->maintainabilityIndex);
    row("Grade",              r1->complexityGrade,  r2->complexityGrade);

    cout << string(70, '-') << "\n";
    cout << "\n  WINNER (Higher MI = Better): ";
    if (r1->maintainabilityIndex > r2->maintainabilityIndex)
        cout << r1->programName << " is more maintainable!\n";
    else if (r2->maintainabilityIndex > r1->maintainabilityIndex)
        cout << r2->programName << " is more maintainable!\n";
    else
        cout << "Both programs are equally maintainable!\n";

    pauseScreen();
}
void showLeaderboard() {
    printHeader("LEADERBOARD - BEST TO WORST");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }
    CodeRecord temp[MAX_RECORDS];
    for (int i = 0; i < recordCount; i++) temp[i] = records[i];

    for (int i = 0; i < recordCount - 1; i++)
        for (int j = 0; j < recordCount - i - 1; j++)
            if (temp[j].maintainabilityIndex < temp[j+1].maintainabilityIndex)
                swap(temp[j], temp[j+1]);

    cout << left
         << setw(5)  << "Rank"
         << setw(22) << "Program"
         << setw(10) << "Language"
         << setw(10) << "MI Score"
         << setw(8)  << "CC"
         << setw(6)  << "Grade" << "\n";
    cout << string(62, '-') << "\n";

    for (int i = 0; i < recordCount; i++) {
        cout << fixed << setprecision(2)
             << left
             << setw(5)  << (i + 1)
             << setw(22) << temp[i].programName.substr(0,20)
             << setw(10) << temp[i].language.substr(0,8)
             << setw(10) << temp[i].maintainabilityIndex
             << setw(8)  << temp[i].cyclomaticComplexity
             << setw(6)  << temp[i].complexityGrade << "\n";
    }
    pauseScreen();
}
void showSummary() {
    printHeader("SUMMARY STATISTICS");

    if (recordCount == 0) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }

    double totalMI = 0, totalCC = 0;
    int    totalLines = 0;
    int    gradeCount[5] = {0}; // A B C D F
    double maxMI = records[0].maintainabilityIndex;
    double minMI = records[0].maintainabilityIndex;
    string bestProg = records[0].programName;
    string worstProg = records[0].programName;

    for (int i = 0; i < recordCount; i++) {
        totalMI    += records[i].maintainabilityIndex;
        totalCC    += records[i].cyclomaticComplexity;
        totalLines += records[i].totalLines;

        if (records[i].maintainabilityIndex > maxMI) {
            maxMI = records[i].maintainabilityIndex;
            bestProg = records[i].programName;
        }
        if (records[i].maintainabilityIndex < minMI) {
            minMI = records[i].maintainabilityIndex;
            worstProg = records[i].programName;
        }

        string g = records[i].complexityGrade;
        if (g=="A") gradeCount[0]++;
        else if (g=="B") gradeCount[1]++;
        else if (g=="C") gradeCount[2]++;
        else if (g=="D") gradeCount[3]++;
        else gradeCount[4]++;
    }

    cout << fixed << setprecision(2);
    cout << "  Total Programs Analyzed : " << recordCount      << "\n";
    cout << "  Total Lines of Code     : " << totalLines       << "\n";
    cout << "  Average MI Score        : " << (totalMI/recordCount) << " / 100\n";
    cout << "  Average CC Score        : " << (totalCC/recordCount) << "\n";
    cout << "  Best Program            : " << bestProg << " (MI=" << maxMI << ")\n";
    cout << "  Worst Program           : " << worstProg << " (MI=" << minMI << ")\n";
    cout << "\n  Grade Distribution:\n";
    cout << "  A (Excellent) : " << gradeCount[0] << "\n";
    cout << "  B (Good)      : " << gradeCount[1] << "\n";
    cout << "  C (Moderate)  : " << gradeCount[2] << "\n";
    cout << "  D (Poor)      : " << gradeCount[3] << "\n";
    cout << "  F (Critical)  : " << gradeCount[4] << "\n";
    pauseScreen();
}
void exportReport() {
    printHeader("EXPORT REPORT");

    string filename = "complexity_report.txt";
    ofstream report(filename);
    if (!report) {
        cout << "  [ERROR] Could not create report file.\n";
        pauseScreen(); return;
    }

    report << "=========================================\n";
    report << "   CODE COMPLEXITY ANALYZER - REPORT\n";
    report << "=========================================\n\n";
    report << "Total Programs: " << recordCount << "\n\n";

    for (int i = 0; i < recordCount; i++) {
        CodeRecord& r = records[i];
        report << "-----------------------------------------\n";
        report << "ID            : " << r.id           << "\n";
        report << "Program Name  : " << r.programName  << "\n";
        report << "Language      : " << r.language     << "\n";
        report << "Total Lines   : " << r.totalLines   << "\n";
        report << "Code Lines    : " << r.codeLines    << "\n";
        report << "Comment Lines : " << r.commentLines << "\n";
        report << "Functions     : " << r.functionCount   << "\n";
        report << "Loops         : " << r.loopCount       << "\n";
        report << "Conditions    : " << r.conditionCount  << "\n";
        report << "Cyclomatic CC : " << r.cyclomaticComplexity  << "\n";
        report << "Maintainability: " << r.maintainabilityIndex << " / 100\n";
        report << "Grade         : " << r.complexityGrade
               << " (" << gradeDescription(r.complexityGrade) << ")\n";
    }
    report << "\n=========================================\n";
    report.close();

    cout << "  ?  Report exported to '" << filename << "'\n";
    pauseScreen();
}
void showMenu() {
    printHeader("MAIN MENU");
    cout << "  1.  Add New Code Analysis\n";
    cout << "  2.  Display All Records\n";
    cout << "  3.  Search Record\n";
    cout << "  4.  Update Record\n";
    cout << "  5.  Delete Record\n";
    cout << "  6.  Compare Two Programs\n";
    cout << "  7.  Leaderboard (Best to Worst)\n";
    cout << "  8.  Summary Statistics\n";
    cout << "  9.  Export Report to File\n";
    cout << "  0.  Exit\n\n";
    cout << "  Choice: ";
}
int main() {
    loadFromFile();

    cout << "\n";
    cout << "  +------------------------------------------+\n";
    cout << "  ¦      CODE COMPLEXITY ANALYZER  v1.0     ¦\n";
    cout << "  ¦    Analyze • Compare • Improve Code     ¦\n";
    cout << "  +------------------------------------------+\n";
    cout << "\n  " << recordCount << " record(s) loaded from file.\n";
    pauseScreen();

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: addRecord();      break;
            case 2: displayAll();     break;
            case 3: searchRecord();   break;
            case 4: updateRecord();   break;
            case 5: deleteRecord();   break;
            case 6: compareRecords(); break;
            case 7: showLeaderboard();break;
            case 8: showSummary();    break;
            case 9: exportReport();   break;
            case 0:
                cout << "\n  Goodbye! Keep writing clean code!\n\n";
                break;
            default:
                cout << "  [!] Invalid choice. Try again.\n";
                pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
