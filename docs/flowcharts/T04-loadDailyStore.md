# T04 - loadDailyStore(dataDir)

- Người thực hiện: Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- Reviewer: Nguyễn Quốc Bảo (`lngqb-1107`)
- Mã nguồn: `src/main.cpp` (`// === T04: loadDailyStore ===`)

Input: `dataDir` (`string`, thư mục chứa tệp `daily_store.csv`).
Output: `records` (`vector<DayRecord>`, danh sách các dòng hợp lệ; các dòng lỗi bị bỏ qua và in cảnh báo kèm số dòng `lineNumber` ra `cerr`).

## 1. Flowchart luồng đọc và kiểm lỗi CSV (`loadDailyStore`)

![Flowchart T04 - loadDailyStore](T04-loadDailyStore.drawio.png)

## 2. Flowchart các hàm hỗ trợ (`splitBycomma`, `parseNonNegativeLong`, `isValidDate`)

![Flowchart T04 - Helpers](T04-helpers.drawio.png)

## 3. Pseudocode

```text
FUNCTION splitBycomma(line):
    cols = empty vector
    start = 0
    WHILE true DO
        comma = line.find(',', start)
        IF comma == string::npos THEN
            cols.push_back(line.substr(start))
            BREAK
        cols.push_back(line.substr(start, comma - start))
        start = comma + 1
    RETURN cols

FUNCTION parseNonNegativeLong(text, result):
    IF text.empty() THEN RETURN false
    value = 0
    FOR i = 0 TO text.size() - 1 DO
        IF text[i] < '0' OR text[i] > '9' THEN RETURN false
        value = value * 10 + (text[i] - '0')
    result = value
    RETURN true

FUNCTION isValidDate(date):
    IF date.size() != 10 OR date[4] != '-' OR date[7] != '-' THEN
        RETURN false
    IF NOT parseNonNegativeLong(date.substr(0, 4), year) THEN RETURN false
    IF NOT parseNonNegativeLong(date.substr(5, 2), month) THEN RETURN false
    IF NOT parseNonNegativeLong(date.substr(8, 2), day) THEN RETURN false
    RETURN (month >= 1 AND month <= 12) AND (day >= 1 AND day <= 31)

FUNCTION loadDailyStore(dataDir):
    records = empty vector
    filePath = dataDir + "/daily_store.csv"
    OPEN file(filePath)
    IF NOT file.is_open() THEN
        PRINT "Error opening file: " + filePath TO cerr
        RETURN records
    lineNumber = 0
    WHILE getline(file, line) DO
        lineNumber = lineNumber + 1
        IF line ends with '\r' THEN strip trailing '\r'
        IF lineNumber == 1 OR line.empty() THEN CONTINUE
        cols = splitBycomma(line)
        IF cols.size() != 7 OR cols[0].empty() OR cols[1].empty() THEN
            PRINT "Warning at line " + lineNumber + ": Invalid Column" TO cerr
            CONTINUE
        IF NOT isValidDate(cols[0]) THEN
            PRINT "Warning at line " + lineNumber + ": Invalid Date" TO cerr
            CONTINUE
        ok = parseNonNegativeLong(cols[2..6] into visitors, orders, revenue, target_revenue, stockout_products)
        IF NOT ok OR target_revenue <= 0 THEN
            PRINT "Warning at line " + lineNumber + ": Invalid Numeric Value" TO cerr
            CONTINUE
        rec = DayRecord(cols[0], cols[1], visitors, orders, revenue, target_revenue, stockout_products)
        records.push_back(rec)
    RETURN records
```

## 4. Giả định & Giới hạn
- Chương trình chỉ đọc duy nhất tệp `<dataDir>/daily_store.csv` ở chế độ chỉ đọc (`ifstream`), không đọc thêm tệp khác và không chỉnh sửa dữ liệu gốc trong `data/`.
- `isValidDate()` kiểm tra khuôn dạng `YYYY-MM-DD` (10 ký tự), tháng `1..12` và ngày `1..31` theo phạm vi cơ bản.
- Bắt buộc `target_revenue > 0` và các trường số còn lại là số nguyên không âm để đảm bảo phép tính KPI chia an toàn.
