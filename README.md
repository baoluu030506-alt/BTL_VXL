# BÀI TẬP LỚN VI XỬ LÝ – VI ĐIỀU KHIỂN (CO3009)

**Đề tài:** Hệ thống đèn giao thông 2 tuyến đường trên mạch XNUCLEO-F103RB  
**Lớp:** L02  
**Nền tảng:** STM32F103RB – STM32CubeIDE

## 1. Giới thiệu dự án

Dự án xây dựng hệ thống điều khiển đèn giao thông hai tuyến đường, sử dụng **Scheduler Delta Delay**, **Software Timer** và **máy trạng thái hữu hạn (FSM)**. Hệ thống sử dụng hai module đèn giao thông, bốn nút nhấn, màn hình LCD 16×2 giao tiếp I2C và cảm biến DHT20 để hiển thị nhiệt độ, độ ẩm.

Hệ thống đã được nhóm trình diễn trên phần cứng và được giảng viên duyệt.

## 2. Các chức năng và chế độ hoạt động

| Chế độ | Chức năng |
|---|---|
| **Mode 1 – Automatic** | Điều khiển luân phiên đèn Đỏ – Xanh – Vàng giữa hai tuyến; hiển thị thời gian đếm ngược và nhiệt độ, độ ẩm trên LCD. |
| **Mode 2 – CFG_RED** | Chỉnh thời gian Đỏ; hai tuyến nhấp nháy đèn Đỏ. |
| **Mode 3 – CFG_YELLOW** | Chỉnh thời gian Vàng; hai tuyến nhấp nháy đèn Vàng. |
| **Mode 4 – CFG_GREEN** | Chỉnh thời gian Xanh; hai tuyến nhấp nháy đèn Xanh. |
| **Mode 5 – Manual** | Người dùng nhấn nút 2 để đổi quyền ưu tiên; tuyến đang Xanh chuyển qua Vàng trước khi tuyến còn lại bật Xanh. |

Sau khi khởi động hoặc reset, hệ thống ở **Mode 1**, **tuyến 1 Đỏ – tuyến 2 Xanh**. Thời gian mặc định: **Đỏ 5 giây, Xanh 3 giây, Vàng 2 giây**, đảm bảo **Đỏ = Xanh + Vàng**.

## 3. Hướng dẫn vận hành

- **Nút 1:** Chuyển tuần tự **Mode 1 → 2 → 3 → 4 → 5 → 1**.
- **Nút 2:** Tăng thời gian khi ở Mode 2–4; chuyển trạng thái đèn ở Mode 5.
- **Nút 3:** Giảm thời gian khi ở Mode 2–4.
- **Nút 4:** Xác nhận lưu giá trị thời gian trong Mode 2–4.

Trong chế độ chỉnh thời gian, có thể **nhấn giữ nút 2 hoặc 3** để tăng/giảm liên tục. Giá trị chỉnh được giới hạn từ **1 đến 99 giây**; phải nhấn **nút 4** để lưu. Riêng thời gian Đỏ, hệ thống chỉ lưu khi giá trị mới lớn hơn thời gian Vàng hiện tại. Các giá trị liên quan được cập nhật để duy trì quan hệ Đỏ = Xanh + Vàng.

Trong **Mode 5**, sau khi nhấn nút 2, hệ thống chờ hết thời gian đèn Vàng trước khi chuyển quyền ưu tiên. Khi nhấn nút 1 ở Mode 5, hệ thống trở lại Mode 1 và khởi tạo chu kỳ tự động từ đầu.

## 4. Cấu trúc mã nguồn

```text
BTL_VXL/
├── Core/
│   ├── Inc/                  # Header các module
│   │   ├── global.h
│   │   ├── scheduler.h
│   │   ├── software_timer.h
│   │   ├── button.h
│   │   ├── traffic_light.h
│   │   ├── fsm_traffic.h
│   │   ├── dht20.h
│   │   └── i2c_lcd.h
│   ├── Src/
│   │   ├── main.c            # Khởi tạo ngoại vi, đăng ký task
│   │   ├── global.c          # Biến trạng thái và thời gian
│   │   ├── scheduler.c       # Scheduler Delta Delay
│   │   ├── software_timer.c  # Software Timer
│   │   ├── button.c          # Đọc nút và chống dội phím
│   │   ├── traffic_light.c   # Điều khiển hai tuyến đèn
│   │   ├── fsm_traffic.c     # Máy trạng thái 5 chế độ
│   │   ├── dht20.c           # Cảm biến nhiệt độ/độ ẩm
│   │   └── i2c_lcd.c         # LCD giao tiếp I2C
│   └── Startup/
├── Drivers/                 # STM32 HAL và CMSIS
├── BTL_VXL.ioc              # Cấu hình STM32CubeMX
└── README.md
```

## 5. Scheduler và các tác vụ

Scheduler sử dụng mảng tĩnh với tối đa **10 task** và thuật toán **Delta Delay**. Hàm `SCH_Update()` có độ phức tạp **O(1)** và được gọi trong ngắt TIM2 chu kỳ **10 ms**.

| Task | Delay ban đầu | Chu kỳ |
|---|---:|---:|
| `timerRun` | 0 ms | 10 ms |
| `button_reading` | 0 ms | 10 ms |
| `fsm_traffic_run` | 10 ms | 10 ms |
| `dht20_read` | 100 ms | 2000 ms |

**Software Timer 0** phục vụ đếm ngược 1000 ms trong chế độ tự động và chuyển đèn Vàng của chế độ bằng tay. **Software Timer 1** tạo chu kỳ 250 ms để nhấp nháy đèn khi chỉnh thời gian.

## 6. Build và nạp chương trình

1. Clone mã nguồn (sau khi hợp nhất phiên bản nộp bài vào `main`):

   ```bash
   git clone https://github.com/baoluu030506-alt/BTL_VXL.git
   ```

2. Mở **STM32CubeIDE → File → Open Projects from File System** và chọn thư mục `BTL_VXL`.
3. Kiểm tra **NUCLEO-F103RB**, cấu hình **SYS → Debug: Serial Wire** và các ngoại vi GPIO, I2C1, TIM2 trong file `BTL_VXL.ioc`.
4. Chọn **Build Project** hoặc nhấn **Ctrl + B**.
5. Kết nối mạch qua **ST-LINK USB**, chọn **Run** để nạp và chạy; hoặc **Debug → Resume (F8)**.

## 7. Kết nối và giao tiếp ngoại vi

- Hai module đèn giao thông nhận tín hiệu điều khiển qua GPIO, mỗi tuyến sử dụng 2 bit mã hóa trạng thái: `00` Tắt, `01` Vàng, `10` Xanh, `11` Đỏ.
- Nút nhấn được đọc qua GPIO và xử lý chống dội bằng hai mẫu liên tiếp, chu kỳ đọc 10 ms.
- **I2C1:** PB8 (SCL), PB9 (SDA). Địa chỉ I2C 7-bit: **DHT20 `0x38`**, **LCD `0x21`**.
- **TIM2:** Ngắt định kỳ 10 ms để cập nhật Scheduler.

## 8. Phân công thành viên

| Thành viên | Nhiệm vụ chính |
|---|---|
| **Lưu Gia Bảo** | Khởi tạo dự án, cấu hình phần cứng, xây dựng Scheduler và Software Timer; tích hợp và hoàn thiện hệ thống. |
| **Vũ Chí Hưng** | Hiện thực FSM điều khiển giao thông, module Traffic Light và cảm biến DHT20. |
| **Đặng Hồng Anh** | Hiện thực module Button, chống dội phím và LCD I2C. |

## 9. Tài liệu và video demo

- **Video demo:** https://drive.google.com/drive/folders/1CPbygMmuAijPz_ABNudZujPgf4dDn-1Y
- **Báo cáo:** Bài tập lớn CO3009 – Hệ thống đèn giao thông 2 tuyến đường trên mạch XNUCLEO-F103RB.
