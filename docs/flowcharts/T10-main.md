# T10 - main(argc, argv)

- Assignee: Khoi (`ngockhoihoang2008-ux`)
- Reviewer: Bao (`lngqb-1107`)
- Source: `src/main.cpp` (`// === T10: main ===`)

Input / Output:
- Cu phap dong lenh: `p6 <data_dir> [store_id] [date]`
  - `<data_dir>` (bat buoc): thu muc chua tep `daily_store.csv`.
  - `[store_id]` (tuy chon): mac dinh `"S001"`.
  - `[date]` (tuy chon): mac dinh ngay moi nhat co du lieu hop le cua cua hang (`days.size() - 1`).
- Dau ra:
  - In thong bao loi ro rang ra `cerr` va tra ve `1` neu sai so luong tham so, tep rong/khong co du lieu hop le, cua hang khong co du lieu, hoac khong tim thay ngay.
  - Khi hop le, goi lan luot `printReport(days, idx)`, `printTrend(days)`, `printSummary(days)` va tra ve `0`.

## 1. Flowchart luong chinh `main(argc, argv)`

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

## 3. Gia dinh & Luu y
- Luong chinh khong tu doc/ghi tep nao ngoai viec truyen `dataDir` cho `loadDailyStore(dataDir)` (T04) va khong tu danh dau `APPROVED`.
- Khi `data/edge/empty` hoac file khong mo duoc, `loadDailyStore()` tra ve vector rong, `main()` in thong bao loi ra `cerr` va dung an toan (khong crash).
- `main()` phu thuoc vao `printReport(days, idx)` (T08) va `printTrend(days)`, `printSummary(days)` (T09).
