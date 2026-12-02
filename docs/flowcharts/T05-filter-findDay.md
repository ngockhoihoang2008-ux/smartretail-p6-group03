# T05 - filterByStore(records, storeId) & findDay(days, targetDate)

- Assignee: Khoi (`ngockhoihoang2008-ux`)
- Reviewer: Long (`adamnguyen443-byte`)
- Source: `src/main.cpp` (`// === T05: filterByStore & findDay ===`)

Input / Output:
- `filterByStore(records, storeId)`: nhan `records` (`vector<DayRecord>`) va `storeId` (`string`), tra ve `storeDays` (`vector<DayRecord>`) chi chua cac ban ghi cua cua hang do, da sap xep tang dan theo chuoi `date` (`YYYY-MM-DD`) bang Bubble Sort.
- `binarySearchDay(days, targetDate, left, right)`: ham de quy tim kiem nhi phan theo `date` tren `days` da sap xep, tra ve vi tri `mid` hoac `-1` neu khong thay.
- `findDay(days, targetDate)`: goi `binarySearchDay(days, targetDate, 0, days.size() - 1)` va tra ve vi tri cua ngay can tim hoac `-1`.

## 1. Flowchart loc theo cua hang va sap xep ngay (`filterByStore`)

![Flowchart T05 - filterByStore](T05-filterByStore.drawio.png)

## 2. Flowchart tim kiem nhi phan de quy (`findDay` & `binarySearchDay`)

![Flowchart T05 - findDay](T05-findDay.drawio.png)

## 3. Pseudocode

```text
FUNCTION filterByStore(records, storeId):
    storeDays = empty vector
    FOR i = 0 TO records.size() - 1 DO
        IF records[i].store_id == storeId THEN
            storeDays.push_back(records[i])
    n = storeDays.size()
    FOR i = 0 TO n - 2 DO
        FOR j = 0 TO n - 2 - i DO
            IF storeDays[j].date > storeDays[j + 1].date THEN
                temp = storeDays[j]
                storeDays[j] = storeDays[j + 1]
                storeDays[j + 1] = temp
    RETURN storeDays

FUNCTION binarySearchDay(days, targetDate, left, right):
    IF left > right THEN
        RETURN -1
    mid = left + (right - left) / 2
    IF days[mid].date == targetDate THEN
        RETURN mid
    IF days[mid].date < targetDate THEN
        RETURN binarySearchDay(days, targetDate, mid + 1, right)
    RETURN binarySearchDay(days, targetDate, left, mid - 1)

FUNCTION findDay(days, targetDate):
    RETURN binarySearchDay(days, targetDate, 0, days.size() - 1)
```

## 4. Gia dinh (Assumptions)
- Moi cua hang (`store_id`) co toi da 1 ban ghi hop le cho moi ngay (`date`) trong `daily_store.csv` (da kiem tra tren toan bo `data/sample`, `data/full`, `data/edge/empty`, `data/edge/dirty`).
- `filterByStore()` sap xep on dinh tang dan theo chuoi `YYYY-MM-DD`, va `binarySearchDay()` tim kiem nhi phan de quy O(log n) tren danh sach ngay duy nhat nay; tra ve `-1` khi danh sach rong hoac khong tim thay ngay.
