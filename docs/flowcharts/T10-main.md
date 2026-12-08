# T10 - main(argc, argv)

- Người thực hiện: Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- Reviewer: Nguyễn Quốc Bảo (`lngqb-1107`)
- Mã nguồn: `src/main.cpp` (`// === T10: main ===`)

Input / Output:
- Cú pháp dòng lệnh: `p6 <data_dir> [store_id] [date]`
  - `<data_dir>` (bắt buộc): thư mục chứa tệp `daily_store.csv`.
  - `[store_id]` (tùy chọn): mặc định `"S001"`.
  - `[date]` (tùy chọn): mặc định ngày mới nhất có dữ liệu hợp lệ của cửa hàng (`days.size() - 1`).
- Đầu ra:
  - In thông báo lỗi rõ ràng ra `cerr` và trả về `1` nếu sai số lượng tham số, tệp rỗng/không có dữ liệu hợp lệ, cửa hàng không có dữ liệu, hoặc không tìm thấy ngày.
  - Khi hợp lệ, gọi lần lượt `printReport(days, idx)`, `printTrend(days)`, `printSummary(days)` và trả về `0`.

## 1. Flowchart luồng chính `main(argc, argv)`

![Flowchart T10 - main](T10-main.drawio.png)

## 2. Pseudocode

```text
FUNCTION main(argc, argv):
    IF argc < 2 OR argc > 4 THEN
        PRINT usage error to cerr
        RETURN 1
    END IF

    dataDir = argv[1]
    IF argc >= 3 THEN
        storeId = argv[2]
    ELSE
        storeId = "S001"
    END IF

    hasDateArg = (argc == 4)
    IF hasDateArg THEN
        targetDate = argv[3]
    ELSE
        targetDate = ""
    END IF

    records = loadDailyStore(dataDir)
    IF records.empty() THEN
        PRINT no valid data error to cerr
        RETURN 1
    END IF

    days = filterByStore(records, storeId)
    IF days.empty() THEN
        PRINT store not found error to cerr
        RETURN 1
    END IF

    idx = -1
    IF hasDateArg THEN
        idx = findDay(days, targetDate)
        IF idx == -1 THEN
            PRINT date not found error to cerr
            RETURN 1
        END IF
    ELSE
        idx = days.size() - 1
    END IF

    printReport(days, idx)
    printTrend(days)
    printSummary(days)

    RETURN 0
END FUNCTION
```

## 3. Giả định & Lưu ý
- Luồng chính không tự đọc/ghi tệp nào ngoài việc truyền `dataDir` cho `loadDailyStore(dataDir)` (`T04`) và không tự đánh dấu `APPROVED`.
- Khi `data/edge/empty` hoặc tệp không mở được, `loadDailyStore()` trả về vector rỗng, `main()` in thông báo lỗi ra `cerr` và dừng an toàn (không crash).
- `main()` tích hợp trọn vẹn các mô-đun `T04` (`loadDailyStore`), `T05` (`filterByStore`, `findDay`), `T08` (`printReport`) và `T09` (`printTrend`, `printSummary`) đã được merge trên `main`.
