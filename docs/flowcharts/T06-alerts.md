# T06 – Alert Rules, Day Evaluation & Stable Bubble Sort

- **Assignee:** Nguyễn Quốc Bảo (`lngqb-1107`)
- **Reviewer:** Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- **Source file:** `src/main.cpp` (`// === T06: Alert Rules & Stable Bubble Sort ===`)

---

## 1. Specification (Input / Output)

| Function | Input | Output | Description |
| :--- | :--- | :--- | :--- |
| `checkInventory(d, alert)` | `d`: `DayRecord`, `alert`: `Alert&` | `bool` (`true` if `d.stockout_products > 3`) | Rule 1 (`HIGH`, `severity = 3`): Inventory Issue |
| `checkConversion(d, alert)` | `d`: `DayRecord`, `alert`: `Alert&` | `bool` (`true` if `d.visitors > 0` and `conversion < 20.0`) | Rule 2 (`HIGH`, `severity = 3`): Low Conversion (skips when `visitors <= 0`) |
| `checkTarget(d, alert)` | `d`: `DayRecord`, `alert`: `Alert&` | `bool` (`true` if `d.target_revenue > 0` and `target < 80.0`) | Rule 3 (`MEDIUM`, `severity = 2`): Sales Below Target |
| `sortAlerts(alerts)` | `alerts`: `vector<Alert>&` | `void` (in-place sorted `alerts`) | Stable Bubble Sort: `HIGH` (`3`) before `MEDIUM` (`2`), preserving rule order on ties |
| `evaluateDay(d)` | `d`: `DayRecord` | `vector<Alert>` | Evaluates Rules 1 → 2 → 3 in order, then calls `sortAlerts(alerts)` |

---

## 2. Flowcharts

### 2.1. Core Function: `evaluateDay(d)`

![Flowchart T06 - evaluateDay](T06-evaluateDay.drawio.png)

### 2.2. Alert Rule Functions: `checkInventory`, `checkConversion`, `checkTarget`

![Flowchart T06 - checkRules](T06-checkRules.drawio.png)

### 2.3. Stable Bubble Sort: `sortAlerts(alerts)`

![Flowchart T06 - sortAlerts](T06-sortAlerts.drawio.png)

---

## 3. Pseudocode

```text
FUNCTION checkInventory(d, alert):
    IF d.stockout_products <= 3 THEN
        RETURN false
    alert.severity <- 3
    alert.type     <- "Inventory Issue"
    alert.detail   <- to_string(d.stockout_products) + " products out of stock"
    alert.action   <- "Check and restock shelves"
    RETURN true

FUNCTION checkConversion(d, alert):
    IF d.visitors <= 0 THEN
        RETURN false
    conversion <- d.orders * 100.0 / d.visitors
    IF conversion >= 20.0 THEN
        RETURN false
    alert.severity <- 3
    alert.type     <- "Low Conversion"
    alert.detail   <- formatRate(conversion) + "% < threshold 20%"
    alert.action   <- "Review customer engagement"
    RETURN true

FUNCTION checkTarget(d, alert):
    IF d.target_revenue <= 0 THEN
        RETURN false
    target <- d.revenue * 100.0 / d.target_revenue
    IF target >= 80.0 THEN
        RETURN false
    alert.severity <- 2
    alert.type     <- "Sales Below Target"
    alert.detail   <- formatRate(target) + "% < threshold 80%"
    alert.action   <- "Add staff support"
    RETURN true

FUNCTION sortAlerts(alerts):
    n <- alerts.size()
    FOR i <- 0 TO n - 2 DO
        FOR j <- 0 TO n - 2 - i DO
            IF alerts[j].severity < alerts[j + 1].severity THEN
                temp          <- alerts[j]
                alerts[j]     <- alerts[j + 1]
                alerts[j + 1] <- temp
    RETURN

FUNCTION evaluateDay(d):
    alerts <- empty vector
    IF checkInventory(d, alert) == true THEN
        alerts.push_back(alert)
    IF checkConversion(d, alert) == true THEN
        alerts.push_back(alert)
    IF checkTarget(d, alert) == true THEN
        alerts.push_back(alert)
    sortAlerts(alerts)
    RETURN alerts
```
