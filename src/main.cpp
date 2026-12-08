#include <iostream> 
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// === T03: createDayRecord, createAlert ===
struct DayRecord {
    string date;
    string store_id;
    int visitors;
    int orders;
    long long revenue;
    long long target_revenue;
    int stockout_products;
};

DayRecord createDayRecord(const string& date, const string& store_id, int visitors, int orders, long long revenue, long long target_revenue, int stockout_products){
    DayRecord d;
    d.date = date;
    d.store_id = store_id;
    d.visitors = visitors;
    d.orders = orders;
    d.revenue = revenue;
    d.target_revenue = target_revenue;
    d.stockout_products = stockout_products;
    return d;
}
struct Alert {
    int severity;
    string type;
    string detail;
    string action;
};
Alert createAlert(int severity, const string& type, const string& detail, const string& action){
    Alert a;
    a.severity = severity;
    a.type = type;
    a.detail = detail;
    a.action = action;
    return a;
}
// === T04: loadDailyStore ===
vector<string> splitBycomma(const string& line) {
    vector<string> cols;
    size_t start = 0;
    while (true){
        size_t comma = line.find(',', start);
        if (comma == string::npos) {
            cols.push_back(line.substr(start));
            break;
        }
        cols.push_back(line.substr(start, comma - start));
        start = comma + 1;
    }
    return cols;
    }
bool parseNonNegativeLong(const string& text, long long& result) {
    if (text.empty()) return false;
    long long value = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
        value = value * 10 + (text[i] - '0');}

    result = value;
    return true;
    }
bool isValidDate(const string& date){
    if(date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    long long year=0, month=0, day=0;
    if(!parseNonNegativeLong(date.substr(0,4), year)) return false;
    if(!parseNonNegativeLong(date.substr(5,2), month)) return false;
    if(!parseNonNegativeLong(date.substr(8,2), day)) return false;
    return (month >= 1 && month <= 12) && (day >= 1 && day <= 31);
    }
vector<DayRecord> loadDailyStore(const string& dataDir) {
    vector<DayRecord> records;
    string filePath = dataDir + "/daily_store.csv";
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filePath << endl;
        return records;
    }
    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line=line.substr(0, line.size() - 1);
        }
        if (lineNumber == 1 || line.empty()) continue;
        vector<string> cols = splitBycomma(line);
        if (cols.size() != 7 || cols[0].empty() || cols[1].empty()) {
            cerr << "Warning at line " << lineNumber << ": Invalid Column\n " << line << endl;
            continue;
        }
        if (!isValidDate(cols[0])) {
            cerr << "Warning at line " << lineNumber << ": Invalid Date\n " << line << endl;
            continue;
        }
        long long visitors, orders, revenue, target_revenue, stockout_products;
        bool ok = parseNonNegativeLong(cols[2], visitors) && parseNonNegativeLong(cols[3], orders) &&
                  parseNonNegativeLong(cols[4], revenue) && parseNonNegativeLong(cols[5], target_revenue) &&
                  parseNonNegativeLong(cols[6], stockout_products);
        if (!ok || target_revenue <= 0){
            cerr << "Warning at line " << lineNumber << ": Invalid Numeric Value\n " << line << endl;
            continue;
        }
        DayRecord rec;
        rec.date=cols[0];
        rec.store_id=cols[1];
        rec.visitors=static_cast<int>(visitors);
        rec.orders=static_cast<int>(orders);
        rec.revenue=revenue;
        rec.target_revenue=target_revenue;
        rec.stockout_products=static_cast<int>(stockout_products);
        records.push_back(rec);
    }
    return records;
}

// === T05: filterByStore & findDay ===
vector<DayRecord> filterByStore(const vector<DayRecord>& records, const string& storeId) {
    vector<DayRecord> storeDays;
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].store_id == storeId) {
            storeDays.push_back(records[i]);
        }
    }
    int n = static_cast<int>(storeDays.size());
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (storeDays[j].date > storeDays[j + 1].date) {
                DayRecord temp = storeDays[j];
                storeDays[j] = storeDays[j + 1];
                storeDays[j + 1] = temp;
            }
        }
    }
    return storeDays;
}

int binarySearchDay(const vector<DayRecord>& days, const string& targetDate, int left, int right) {
    if (left > right) {
        return -1;
    }
    int mid = left + (right - left) / 2;
    if (days[mid].date == targetDate) {
        return mid;
    }
    if (days[mid].date < targetDate) {
        return binarySearchDay(days, targetDate, mid + 1, right);
    }
    return binarySearchDay(days, targetDate, left, mid - 1);
}

int findDay(const vector<DayRecord>& days, const string& targetDate) {
    return binarySearchDay(days, targetDate, 0, static_cast<int>(days.size()) - 1);
}

string formatRate(double value) {
    long long scaled = static_cast<long long>(value * 100.0 + 0.5);
    long long whole = scaled / 100;
    long long frac = scaled % 100;
    if (frac < 10) {
        return to_string(whole) + ".0" + to_string(frac);
    }
    return to_string(whole) + "." + to_string(frac);
}

bool checkInventory(const DayRecord& d, Alert& alert) {
    if (d.stockout_products <= 3) return false;
    alert.severity = 3;
    alert.type = "Inventory Issue";
    alert.detail = to_string(d.stockout_products) + " products out of stock";
    alert.action = "Check and restock shelves";
    return true;
}

bool checkConversion(const DayRecord& d, Alert& alert) {
    if (d.visitors <= 0) return false;
    double conversion = d.orders * 100.0 / d.visitors;
    if (conversion >= 20.0) return false;
    alert.severity = 3;
    alert.type = "Low Conversion";
    alert.detail = formatRate(conversion) + "% < threshold 20%";
    alert.action = "Review customer engagement";
    return true;
}

bool checkTarget(const DayRecord& d, Alert& alert) {
    if (d.target_revenue <= 0) return false;
    double target = d.revenue * 100.0 / d.target_revenue;
    if (target >= 80.0) return false;
    alert.severity = 2;
    alert.type = "Sales Below Target";
    alert.detail = formatRate(target) + "% < threshold 80%";
    alert.action = "Add staff support";
    return true;
}

void sortAlerts(vector<Alert>& alerts) {
    int n = static_cast<int>(alerts.size());
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (alerts[j].severity < alerts[j + 1].severity) {
                Alert temp = alerts[j];
                alerts[j] = alerts[j + 1];
                alerts[j + 1] = temp;
            }
        }
    }
}

vector<Alert> evaluateDay(const DayRecord& d) {
    vector<Alert> alerts;
    Alert alert;
    if (checkInventory(d, alert)) {
        alerts.push_back(alert);
    }
    if (checkConversion(d, alert)) {
        alerts.push_back(alert);
    }
    if (checkTarget(d, alert)) {
        alerts.push_back(alert);
    }
    sortAlerts(alerts);
    return alerts;
}

// === T07: previousDay, computeKPI ===
int previousDay(const vector<DayRecord>& days, int idx) {
    if (idx > 0 && idx < static_cast<int>(days.size())) {
        return idx - 1;
    } else {
        return -1;
    }
}

void computeKPI(const DayRecord& d, double& conversion, bool& hasConversion, double& target) {
    if (d.visitors > 0) {
        hasConversion = true;
        conversion = d.orders * 100.0 / d.visitors;
    } else {
        hasConversion = false;
        conversion = 0;
    }
    target = d.revenue * 100.0 / d.target_revenue;
}

// === T14: Extension --decide (approvals.csv) ===
struct ApprovalRecord {
    string action_key;
    string decision;
    string decided_by;
};

string makeActionKey(const string& date, const string& storeId, const string& alertType) {
    return date + "|" + storeId + "|" + alertType;
}

vector<ApprovalRecord> loadApprovals(const string& filePath) {
    vector<ApprovalRecord> approvals;
    ifstream file(filePath);
    if (!file.is_open()) {
        return approvals;
    }
    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (line.empty()) continue;
        if (lineNumber == 1 && line == "action_key,decision,decided_by") continue;
        vector<string> cols = splitBycomma(line);
        if (cols.size() != 3 || cols[0].empty() ||
            (cols[1] != "APPROVED" && cols[1] != "REJECTED") || cols[2].empty()) {
            cerr << "Warning at " << filePath << " line " << lineNumber
                 << ": Invalid approval record" << endl;
            continue;
        }
        ApprovalRecord rec;
        rec.action_key = cols[0];
        rec.decision = cols[1];
        rec.decided_by = cols[2];
        approvals.push_back(rec);
    }
    return approvals;
}

int findApproval(const vector<ApprovalRecord>& approvals, const string& actionKey) {
    for (int i = static_cast<int>(approvals.size()) - 1; i >= 0; --i) {
        if (approvals[i].action_key == actionKey) {
            return i;
        }
    }
    return -1;
}

bool appendApproval(const string& filePath, const ApprovalRecord& rec) {
    bool hasContent = false;
    ifstream checkFile(filePath);
    if (checkFile.is_open() && checkFile.peek() != ifstream::traits_type::eof()) {
        hasContent = true;
    }
    checkFile.close();

    ofstream out(filePath, ios::app);
    if (!out.is_open()) {
        cerr << "Error: Cannot open " << filePath << " for writing" << endl;
        return false;
    }
    if (!hasContent) {
        out << "action_key,decision,decided_by\n";
    }
    out << rec.action_key << "," << rec.decision << "," << rec.decided_by << "\n";
    return true;
}

// === T08: printReport ===
void printChange(double current, double previous) {
    long long currentCents = static_cast<long long>(current * 100.0 + 0.5);
    long long previousCents = static_cast<long long>(previous * 100.0 + 0.5);
    long long diffCents = currentCents - previousCents;
    cout << " (previous " << previous << "%, ";
    if (diffCents > 0) {
        cout << "up " << diffCents / 100.0 << " pts)";
    } else if (diffCents < 0) {
        cout << "down " << -diffCents / 100.0 << " pts)";
    } else {
        cout << "no change)";
    }
}

void printReport(const vector<DayRecord>& days, int idx, const vector<ApprovalRecord>& approvals = vector<ApprovalRecord>()) {
    const DayRecord& d = days[idx];
    double conversion = 0, target = 0;
    bool hasConversion = false;
    computeKPI(d, conversion, hasConversion, target);

    int prev = previousDay(days, idx);
    double prevConversion = 0, prevTarget = 0;
    bool prevHasConversion = false;
    if (prev != -1) {
        computeKPI(days[prev], prevConversion, prevHasConversion, prevTarget);
    }

    cout << fixed << setprecision(2);
    cout << "DAILY STORE REPORT - " << d.store_id << " " << d.date << "\n";
    cout << "--------------------------------\n";
    cout << "Visitors: " << d.visitors << "   Orders: " << d.orders << "\n";

    cout << "Conversion Rate    : ";
    if (!hasConversion) {
        cout << "n/a";
        if (prev != -1) {
            cout << " (previous ";
            if (prevHasConversion) {
                cout << prevConversion << "%";
            } else {
                cout << "n/a";
            }
            cout << ")";
        }
    } else {
        cout << conversion << "%";
        if (prev != -1) {
            if (prevHasConversion) {
                printChange(conversion, prevConversion);
            } else {
                cout << " (previous n/a)";
            }
        }
    }
    cout << "\n";

    cout << "Revenue            : " << setprecision(1) << d.revenue / 1000000.0 << "M VND\n";
    cout << setprecision(2);

    cout << "Target Achievement : " << target << "%";
    if (prev != -1) {
        printChange(target, prevTarget);
    }
    cout << "\n";

    cout << "Stock-out Products : " << d.stockout_products;
    if (prev != -1) {
        cout << " (previous " << days[prev].stockout_products << ")";
    }
    cout << "\n";

    cout << "Compared with      : ";
    if (prev != -1) {
        cout << days[prev].date << "\n";
    } else {
        cout << "none (no earlier data)\n";
    }

    vector<Alert> alerts = evaluateDay(d);

    cout << "\nALERTS\n";
    if (alerts.empty()) {
        cout << "No alerts\n";
    }
    for (size_t i = 0; i < alerts.size(); ++i) {
        string level = (alerts[i].severity == 3) ? "[HIGH]" : "[MEDIUM]";
        cout << left << setw(9) << level << setw(21) << alerts[i].type << alerts[i].detail << "\n";
    }

    cout << "\n" << left << setw(40) << "RECOMMENDED ACTIONS" << "Approval\n";
    if (alerts.empty()) {
        cout << "No actions\n";
    }
    int pendingCount = 0;
    for (size_t i = 0; i < alerts.size(); ++i) {
        string line = to_string(i + 1) + ". " + alerts[i].action;
        string key = makeActionKey(d.date, d.store_id, alerts[i].type);
        int appIdx = findApproval(approvals, key);
        string status = "PENDING";
        if (appIdx != -1) {
            status = approvals[appIdx].decision + " (by " + approvals[appIdx].decided_by + ")";
        } else {
            pendingCount++;
        }
        cout << left << setw(40) << line << status << "\n";
    }
    cout << right;
    cout << "Waiting for manager approval: " << pendingCount << "\n";
}

// === T09: printTrend & printSummary ===
string buildAlertCode(const vector<Alert>& alerts) {
    if (alerts.empty()) {
        return "-";
    }
    string alertCode = "";
    for (size_t k = 0; k < alerts.size(); ++k) {
        if (alerts[k].severity == 3) {
            alertCode += "H";
        } else {
            alertCode += "M";
        }
    }
    return alertCode;
}

bool hasHighAlert(const vector<Alert>& alerts) {
    for (size_t k = 0; k < alerts.size(); ++k) {
        if (alerts[k].severity == 3) {
            return true;
        }
    }
    return false;
}

void printTrend(const vector<DayRecord>& days) {
    if (days.empty()) {
        return;
    }
    cout << "\nTREND - " << days[0].store_id << " (" << days.size() << " days)\n";
    cout << left << setw(13) << "Date" << setw(9) << "Conv"
         << setw(9) << "Target" << setw(10) << "Stockout" << "Alerts\n";
    for (size_t i = 0; i < days.size(); ++i) {
        double conversion = 0.0;
        bool hasConversion = false;
        double target = 0.0;
        computeKPI(days[i], conversion, hasConversion, target);
        vector<Alert> alerts = evaluateDay(days[i]);
        string alertCode = buildAlertCode(alerts);

        if (hasConversion) {
            cout << left << setw(13) << days[i].date
                 << setw(9) << (formatRate(conversion) + "%")
                 << setw(9) << (formatRate(target) + "%")
                 << setw(10) << days[i].stockout_products
                 << alertCode << "\n";
        } else {
            cout << left << setw(13) << days[i].date
                 << setw(9) << "n/a"
                 << setw(9) << (formatRate(target) + "%")
                 << setw(10) << days[i].stockout_products
                 << alertCode << "\n";
        }
    }
    cout << right;
}

void printSummary(const vector<DayRecord>& days) {
    if (days.empty()) {
        return;
    }
    int n = static_cast<int>(days.size());
    int highAlertDays = 0;

    bool hasMinConv = false;
    double minConv = 0.0;
    string minConvDate = "";

    int curStreak = 0;
    int curStart = 0;
    int bestStreak = 0;
    int bestStart = 0;
    int bestEnd = 0;

    for (int i = 0; i < n; ++i) {
        double conversion = 0.0;
        bool hasConversion = false;
        double target = 0.0;
        computeKPI(days[i], conversion, hasConversion, target);
        vector<Alert> alerts = evaluateDay(days[i]);

        if (hasHighAlert(alerts)) {
            highAlertDays++;
        }

        if (hasConversion && (!hasMinConv || conversion < minConv)) {
            hasMinConv = true;
            minConv = conversion;
            minConvDate = days[i].date;
        }

        if (!alerts.empty()) {
            if (curStreak == 0) {
                curStart = i;
            }
            curStreak++;
            if (curStreak > bestStreak) {
                bestStreak = curStreak;
                bestStart = curStart;
                bestEnd = i;
            }
        } else {
            curStreak = 0;
        }
    }

    cout << "\nSUMMARY\n";
    cout << "Days with HIGH alerts : " << highAlertDays << "/" << n << "\n";
    if (hasMinConv) {
        cout << "Lowest conversion     : " << minConvDate << " ("
             << fixed << setprecision(2) << minConv << "%)\n";
    } else {
        cout << "Lowest conversion     : n/a\n";
    }
    if (bestStreak > 0) {
        cout << "Longest alert streak  : " << bestStreak << " days ("
             << days[bestStart].date << " -> " << days[bestEnd].date << ")\n";
    } else {
        cout << "Longest alert streak  : 0 days\n";
    }
}

// === T10: main ===
int main(int argc, char* argv[]) {
    int decidePos = argc;
    for (int i = 1; i < argc; ++i) {
        if (string(argv[i]) == "--decide") {
            decidePos = i;
            break;
        }
    }

    int posCount = decidePos - 1;
    if (posCount < 1 || posCount > 3) {
        cerr << "Usage: p6 <data_dir> [store_id] [date] [--decide <number> APPROVED|REJECTED <approver>]" << endl;
        return 1;
    }

    bool hasDecide = (decidePos < argc);
    long long actionNum = 0;
    string decisionStr = "";
    string approverStr = "";
    if (hasDecide) {
        if (argc - decidePos != 4) {
            cerr << "Usage: p6 <data_dir> [store_id] [date] [--decide <number> APPROVED|REJECTED <approver>]" << endl;
            return 1;
        }
        if (!parseNonNegativeLong(argv[decidePos + 1], actionNum) || actionNum < 1) {
            cerr << "Error: Invalid action number for --decide" << endl;
            return 1;
        }
        decisionStr = argv[decidePos + 2];
        if (decisionStr != "APPROVED" && decisionStr != "REJECTED") {
            cerr << "Error: Decision must be APPROVED or REJECTED" << endl;
            return 1;
        }
        approverStr = argv[decidePos + 3];
        if (approverStr.empty() || approverStr.find(',') != string::npos) {
            cerr << "Error: Invalid approver name" << endl;
            return 1;
        }
    }

    string dataDir = argv[1];
    string storeId = (posCount >= 2) ? argv[2] : "S001";
    bool hasDateArg = (posCount == 3);
    string targetDate = hasDateArg ? argv[3] : "";

    vector<DayRecord> records = loadDailyStore(dataDir);
    if (records.empty()) {
        cerr << "Error: No valid data found in " << dataDir << "/daily_store.csv" << endl;
        return 1;
    }

    vector<DayRecord> days = filterByStore(records, storeId);
    if (days.empty()) {
        cerr << "Error: No data found for store " << storeId << endl;
        return 1;
    }

    int idx = -1;
    if (hasDateArg) {
        idx = findDay(days, targetDate);
        if (idx == -1) {
            cerr << "Error: Date " << targetDate << " not found for store " << storeId << endl;
            return 1;
        }
    } else {
        idx = static_cast<int>(days.size()) - 1;
    }

    const string approvalsPath = "approvals.csv";
    vector<ApprovalRecord> approvals = loadApprovals(approvalsPath);

    if (hasDecide) {
        vector<Alert> dayAlerts = evaluateDay(days[idx]);
        if (dayAlerts.empty()) {
            cerr << "Error: No alerts to decide for " << days[idx].store_id
                 << " on " << days[idx].date << endl;
            return 1;
        }
        if (actionNum > static_cast<long long>(dayAlerts.size())) {
            cerr << "Error: Action number " << actionNum
                 << " out of range (1.." << dayAlerts.size() << ")" << endl;
            return 1;
        }
        ApprovalRecord rec;
        rec.action_key = makeActionKey(days[idx].date, days[idx].store_id,
                                       dayAlerts[actionNum - 1].type);
        rec.decision = decisionStr;
        rec.decided_by = approverStr;
        if (!appendApproval(approvalsPath, rec)) {
            return 1;
        }
        approvals.push_back(rec);
    }

    printReport(days, idx, approvals);
    printTrend(days);
    printSummary(days);

    return 0;
}
