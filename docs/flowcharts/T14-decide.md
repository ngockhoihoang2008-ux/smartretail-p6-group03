# T14 - Extension `--decide` & `approvals.csv`

- Người thực hiện: Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- Reviewer: Nguyễn Thu Hiền (`thuhiennguyen27108-netizen`), Nguyễn Quốc Bảo (`lngqb-1107`)
- Mã nguồn: `src/main.cpp` (`// === T14: Extension --decide (approvals.csv) ===`, `printReport()`, `main()`)

## 1. Mô tả Input / Output
- **Cú pháp mở rộng:**
  `p6 <data_dir> [store_id] [date] [--decide <số_thứ_tự> APPROVED|REJECTED <người_duyệt>]`
- **Tệp lưu quyết định:** `approvals.csv` (tạo tự động tại thư mục chạy hiện tại nếu chưa tồn tại, định dạng 3 cột `action_key,decision,decided_by` với `action_key = date|store_id|alert.type`).
- **Hành vi:**
  - Nếu **không** truyền `--decide` và không có `approvals.csv`, chương trình giữ nguyên đầu ra chuẩn `PENDING` như đặc tả bắt buộc `TC01–TC07`.
  - Khi truyền `--decide`, kiểm tra số thứ tự hành động hợp lệ (`1..alerts.size()`), quyết định thuộc `APPROVED` hoặc `REJECTED`, tên người duyệt hợp lệ (không rỗng, không chứa dấu phẩy `,`) rồi ghi nối dòng mới vào `approvals.csv`.
  - Ở mọi lần chạy sau, chương trình đọc `approvals.csv` và tra cứu bản ghi mới nhất khớp `action_key` để hiển thị `APPROVED (by <người_duyệt>)` hoặc `REJECTED (by <người_duyệt>)` thay cho `PENDING`, đồng thời cập nhật lại số đếm `Waiting for manager approval`.

## 2. Flowchart

![Flowchart T14 - Extension decide](T14-decide.drawio.png)

## 3. Pseudocode

```text
FUNCTION makeActionKey(date, storeId, alertType):
    RETURN date + "|" + storeId + "|" + alertType

FUNCTION loadApprovals(filePath):
    approvals = empty vector
    OPEN file(filePath)
    IF NOT file.is_open() THEN
        RETURN approvals
    lineNumber = 0
    WHILE getline(file, line) DO
        lineNumber = lineNumber + 1
        IF line ends with '\r' THEN strip trailing '\r'
        IF line.empty() THEN CONTINUE
        IF lineNumber == 1 AND line == "action_key,decision,decided_by" THEN CONTINUE
        cols = splitBycomma(line)
        IF cols.size() != 3 OR cols[0].empty() OR (cols[1] != "APPROVED" AND cols[1] != "REJECTED") OR cols[2].empty() THEN
            PRINT warning to cerr
            CONTINUE
        rec = ApprovalRecord(cols[0], cols[1], cols[2])
        approvals.push_back(rec)
    RETURN approvals

FUNCTION findApproval(approvals, actionKey):
    FOR i = approvals.size() - 1 DOWNTO 0 DO
        IF approvals[i].action_key == actionKey THEN
            RETURN i
    RETURN -1

FUNCTION appendApproval(filePath, rec):
    hasContent = (file exists and non-empty)
    OPEN out(filePath, append)
    IF NOT out.is_open() THEN
        PRINT write error to cerr
        RETURN false
    IF NOT hasContent THEN
        WRITE "action_key,decision,decided_by\n" TO out
    WRITE rec.action_key + "," + rec.decision + "," + rec.decided_by + "\n" TO out
    RETURN true
```

Tích hợp trong `main()` và `printReport()`:

```text
IN main(argc, argv):
    Parse optional "--decide <number> APPROVED|REJECTED <approver>" and positional args
    approvals = loadApprovals("approvals.csv")
    IF hasDecide THEN
        dayAlerts = evaluateDay(days[idx])
        IF dayAlerts.empty() OR actionNum > dayAlerts.size() THEN
            PRINT error to cerr
            RETURN 1
        rec = ApprovalRecord(makeActionKey(days[idx].date, days[idx].store_id, dayAlerts[actionNum - 1].type),
                             decisionStr, approverStr)
        IF NOT appendApproval("approvals.csv", rec) THEN
            RETURN 1
        approvals.push_back(rec)
    printReport(days, idx, approvals)

IN printReport(days, idx, approvals):
    pendingCount = 0
    FOR i = 0 TO alerts.size() - 1 DO
        key = makeActionKey(d.date, d.store_id, alerts[i].type)
        appIdx = findApproval(approvals, key)
        IF appIdx != -1 THEN
            status = approvals[appIdx].decision + " (by " + approvals[appIdx].decided_by + ")"
        ELSE
            status = "PENDING"
            pendingCount = pendingCount + 1
        PRINT action line and status
    PRINT "Waiting for manager approval: " + pendingCount
```

## 4. Giả định & Ranh giới
- **Không tự động phê duyệt:** Chương trình chỉ ghi nhận quyết định khi người quản lý truyền tường minh cờ `--decide <số_thứ_tự> APPROVED|REJECTED <người_duyệt>`; mặc định mọi hành động mới đều giữ nguyên `PENDING`.
- **Không chạm vào `data/`:** Tệp `approvals.csv` chỉ lưu ở thư mục làm việc hiện tại và đã được thêm vào `.gitignore` để không đẩy tệp tạm lên repository hoặc làm biến đổi dữ liệu đầu vào gốc.
- **Lấy quyết định mới nhất:** Khi một `action_key` được quyết định lại nhiều lần trong `approvals.csv`, `findApproval()` duyệt ngược từ cuối danh sách để luôn hiển thị quyết định sau cùng mà vẫn giữ lại lịch sử append trước đó.
