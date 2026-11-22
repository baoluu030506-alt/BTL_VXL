#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "global.h"

// Hàm khởi tạo và cấu hình ban đầu
void dht20_init(void);

// Hàm yêu cầu DHT20 đo đạc và đọc chuỗi byte dữ liệu về để tính toán
void dht20_read(void);

// Hàm lấy giá trị nhiệt độ để hiển thị lên LCD
float dht20_get_temperature(void);

// Hàm lấy giá trị độ ẩm để hiển thị lên LCD
float dht20_get_humidity(void);

#endif /* INC_DHT20_H_ */
