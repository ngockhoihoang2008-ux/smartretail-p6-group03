# T07 – previousDay() & computeKPI()

- **Người làm:** Long (`adamnguyen443-byte`)
- **Reviewer:** Khôi
- **File code:** `src/main.cpp` (đoạn `// === T07: previousDay, computeKPI ===`)

## 1. Mô tả

### previousDay(days, idx)
- Đầu vào: "days" là danh sách ngày có dữ liệu hợp lệ của cửa hàng, đã được xếp theo thứ tự từ cũ đến mới; "idx" là vị trí của ngày được chọn.
- Đầu ra: vị trí của ngày có dữ liệu liền trước, hoặc -1 nếu không có.
- Ý nghĩa: dùng để so sánh sự tăng giảm của các ngày với nhau.

### computeKPI(d, conversion, hasConversion, target)
- Đầu vào: d là dữ liệu của 1 ngày trong file, chứa thông tin về cửa hàng như cửa hàng nào, vào ngày mấy, có bao nhiêu khách vào, có bao nhiêu đơn hàng, doanh thu được bao nhiêu, doanh thu mục tiêu, số sản phẩm hết hàng.
- Đầu ra:
  - conversion: tỉ lệ khách hàng có mua hàng trong ngày, tính theo công thức: số đơn hàng * 100.0 / số khách vào
  - hasConversion: kiểm tra xem có tính được conversion không. Được thì TRUE, không được thì FALSE (FALSE là trường hợp không có khách).
  - target: doanh thu đạt bao nhiêu % so với chỉ tiêu, tính bằng cách: tiền bán được * 100.0 / tiền mục tiêu
- Ý nghĩa: tính 2 chỉ số KPI của 1 ngày để in báo cáo và so sánh với ngày trước.

## 2. Flowchart

### previousDay
![previousDay](T07-previousDay.drawio.png)

### computeKPI
![computeKPI](T07-computeKPI.drawio.png)

## 3. Pseudocode

### previousDay
```
hàm previousDay(days, idx):
    nếu idx > 0 và idx < số phần tử của days thì
        trả về idx - 1
    ngược lại
        trả về -1
kết thúc hàm
```

### computeKPI
```
hàm computeKPI(d, conversion, hasConversion, target):
    nếu d.visitors > 0 thì
        hasConversion = true
        conversion = d.orders * 100.0 / d.visitors
    ngược lại
        hasConversion = false
        conversion = 0
    target = d.revenue * 100.0 / d.target_revenue
kết thúc hàm
```

## 4. Giả định

- `days` chỉ chứa các dòng hợp lệ của 1 cửa hàng (đã lọc ở T04, T05) và đã sắp xếp tăng dần theo ngày, nên "ngày có dữ liệu liền trước" chính là phần tử đứng ngay trước.
- Nhân `100.0` trước khi chia để C++ tính bằng số thực, tránh phép chia nguyên làm mất phần thập phân.
- Dòng có `target_revenue <= 0` đã bị loại ở `loadDailyStore()` (T04), nên phép tính `target` không chia cho 0.
