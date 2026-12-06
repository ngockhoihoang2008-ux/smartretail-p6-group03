# T03 – struct DayRecord, struct Alert, createDayRecord(), createAlert()

- **Assignee:** Hiền (`thuhiennguyen27108-netizen`)
- **Reviewer:** Long (`adamnguyen443-byte`)
- **Source:** `src/main.cpp` (`// === T03: createDayRecord, createAlert ===`)

**Input:** các giá trị của 1 ngày (`createDayRecord`) hoặc của 1 cảnh báo (`createAlert`).
**Output:** `d` (`DayRecord`) hoặc `a` (`Alert`) đã gán đủ các trường.

## 1. Flowchart createDayRecord
![Flowchart T03 - createDayRecord](T03-createDayRecord.drawio.png)

## 2. Flowchart createAlert
![Flowchart T03 - createAlert](T03-createAlert.drawio.png)

## 3. Pseudocode
```text
STRUCT DayRecord
    date              : string
    store_id          : string
    visitors          : integer
    orders            : integer
    revenue           : long integer     
    target_revenue    : long integer     
    stockout_products : integer
END STRUCT

STRUCT Alert
    severity : integer                   
    type     : string
    detail   : string
    action   : string
END STRUCT
FUNCTION createDayRecord(date, store_id, visitors, orders,
                         revenue, target_revenue, stockout_products)
    READ date, store_id, visitors, orders,
         revenue, target_revenue, stockout_products
    DECLARE d AS DayRecord
    SET d.date              = date
    SET d.store_id          = store_id
    SET d.visitors          = visitors
    SET d.orders            = orders
    SET d.revenue           = revenue
    SET d.target_revenue    = target_revenue
    SET d.stockout_products = stockout_products
    RETURN d
END FUNCTION
FUNCTION createAlert(severity, type, detail, action)
    READ severity, type, detail, action
    DECLARE a AS Alert
    SET a.severity = severity
    SET a.type     = type
    SET a.detail   = detail
    SET a.action   = action
    RETURN a
END FUNCTION
```
