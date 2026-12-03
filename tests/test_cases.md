# Test cases

## T07: previousDay, computeKPI

| # | Hàm | Dữ liệu (`data/full`) | Kết quả mong đợi | Kết quả chạy |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `previousDay` | S002, `idx = 0` (ngày đầu tiên) | `-1` | `-1` ✅ |
| 2 | `previousDay` | S002, `idx = days.size()` (ngoài danh sách) | `-1` | `-1` ✅ |
| 3 | `previousDay` | S002 thiếu ngày `2026-08-18`, chọn `2026-08-19` | ngày liền trước là `2026-08-17`, không báo lỗi | `2026-08-17` ✅ |
| 4 | `computeKPI` | S003 `2026-08-15`: visitors = 0, orders = 0, revenue = 0 | `hasConversion = false`, `conversion = 0`, `target = 0.00`, không crash | đúng ✅ |
| 5 | `computeKPI` | S002 `2026-08-17`: visitors = 120, orders = 26, revenue = 67099999, target_revenue = 95000000 | `conversion = 21.67`, `target = 70.63` (không bị chia nguyên) | `21.67`, `70.63` ✅ |
| 6 | `previousDay` | S002, `idx = 1` | `0` | `0` ✅ |
| 7 | `previousDay` | S002, `idx = -1` (chỉ số âm) | `-1` | `-1` ✅ |

Cách chạy: viết tạm một `main()` gọi `loadDailyStore("data/full")`, lọc theo `store_id`, rồi gọi `previousDay()` / `computeKPI()` và in kết quả (`printf("%.2f")`).
