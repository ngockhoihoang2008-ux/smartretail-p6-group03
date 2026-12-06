T03-struct Dayrecord, struct Alert, createDAyRecord, createAlert
- Assignee: Hien (thuhiennguyen27108-ux)
- Reviewer: Long ()
- Source: src/main.cpp (// === T03: struct DayRecord, struct Alert ===)

Input: the values ​​of one day (create DayRecord) or an Alert (create Alert)
Output: d (DayRecord) or a (Alert) da gan du cac truong

![Flowchart T03 - createDayRecord](T03-createDayRecord.drawio.png)
1.Flowchart create DayRecord





![Flowchart T03 - createAlert](T03-createAlert.drawio.png)
2.Flowchart create Alert

3.Pseudocode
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
