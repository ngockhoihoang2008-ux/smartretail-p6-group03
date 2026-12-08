# T05 - filterByStore(records, storeId) & findDay(days, targetDate)

- Người thực hiện: Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- Reviewer: Long (`adamnguyen443-byte`)
- Mã nguồn: `src/main.cpp` (`// === T05: filterByStore & findDay ===`)

Input / Output:
- `filterByStore(records, storeId)`: nhận `records` (`vector<DayRecord>`) và `storeId` (`string`), trả về `storeDays` (`vector<DayRecord>`) chỉ chứa các bản ghi của cửa hàng đó, đã sắp xếp tăng dần theo chuỗi `date` (`YYYY-MM-DD`) bằng Bubble Sort.
- `binarySearchDay(days, targetDate, left, right)`: hàm đệ quy tìm kiếm nhị phân theo `date` trên `days` đã sắp xếp, trả về vị trí `mid` hoặc `-1` nếu không tìm thấy.
- `findDay(days, targetDate)`: gọi `binarySearchDay(days, targetDate, 0, days.size() - 1)` và trả về chỉ số của ngày cần tìm hoặc `-1`.

## 1. Flowchart lọc theo cửa hàng và sắp xếp ngày (`filterByStore`)

![Flowchart T05 - filterByStore](T05-filterByStore.drawio.png)

## 2. Flowchart tìm kiếm nhị phân đệ quy (`findDay` & `binarySearchDay`)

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

## 4. Giả định (Assumptions)
- Mỗi cửa hàng (`store_id`) có tối đa 1 bản ghi hợp lệ cho mỗi ngày (`date`) trong `daily_store.csv` (đã kiểm tra trên toàn bộ `data/sample`, `data/full`, `data/edge/empty`, `data/edge/dirty`).
- `filterByStore()` sắp xếp ổn định tăng dần theo chuỗi `YYYY-MM-DD`, và `binarySearchDay()` tìm kiếm nhị phân đệ quy $O(\log n)$ trên danh sách ngày duy nhất này; trả về `-1` khi danh sách rỗng hoặc không tìm thấy ngày.
