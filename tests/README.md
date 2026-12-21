# Bộ kiểm thử 01 và 02

Chạy toàn bộ bộ test từ thư mục gốc:

```sh
sh tests/run.sh
```

Suite cần GCC, Make, Flex, Bison, Jasmin Assembler và Java. Runner build compiler một lần, sao chép từng chương trình vào thư mục tạm, kiểm tra kết quả rồi dọn thư mục tạm.

## 01 — Lexer, parser và AST

| Mã | Ca kiểm thử | Yêu cầu được kiểm tra |
| --- | --- | --- |
| B1_V01 | Chương trình rỗng | `begin ... end` và danh sách câu lệnh rỗng |
| B1_V02 | Từ khóa, định danh có hậu tố số, comment | Token UPL và comment một/nhiều dòng |
| B1_V03 | Biểu thức | AST thể hiện `*` ưu tiên hơn `+` và ngoặc đổi thứ tự |
| B1_V04 | Câu lệnh điều khiển | AST cho if, if/else, do/while, for và print |
| B1_V05 | Thành phần for tùy chọn | Cú pháp for thiếu init hoặc condition |
| B1_L01 | Ký tự không hỗ trợ | Chẩn đoán lỗi từ vựng có vị trí |
| B1_L02 | Comment chưa đóng | Chẩn đoán comment lỗi có vị trí |
| B1_S01–B1_S03 | Thiếu dấu `;`, thiếu `end`, định danh sai dạng | Từ chối lỗi cú pháp |
| B1_S04 | Nhiều lỗi cú pháp | Phục hồi và báo nhiều lỗi trong một lần chạy |

## 02 — Semantic, TAC và JVM

| Mã | Ca kiểm thử | Yêu cầu được kiểm tra |
| --- | --- | --- |
| B2_V01 | Biểu thức và kiểu int/bool | Phép toán, so sánh, print; kết quả JVM và TAC biểu thức |
| B2_V02 | Shadowing và scope ngang hàng | ID biến phân biệt giữa scope; giá trị chạy đúng |
| B2_V03 | Nhánh if | Nhánh đúng/sai, if không else và if lồng; TAC nhánh |
| B2_V04 | do/while | Thân chạy ít nhất một lần, điều kiện được kiểm tra lại |
| B2_V05 | for | Scope init/body, vòng lặp 0/nhiều lần, TAC vòng lặp |
| B2_V06 | Điều khiển lồng nhau | Tương tác for, do/while, if/else và scope |
| B2_V07 | Hằng số nguyên | Hằng số qua các ngưỡng mã hóa JVM và `INT_MAX` |
| B2_V08 | for vô hạn rỗng | TAC có vòng nhảy lùi; chỉ biên dịch, không chạy class |
| B2_E01 | Dùng trước khai báo | RHS, gán và print đều báo biến chưa khai báo |
| B2_E02 | Khai báo trùng | Báo trùng cùng scope, chấp nhận scope con khác |
| B2_E03 | Khởi tạo và gán sai kiểu | Kiểm tra cả hai hướng int/bool |
| B2_E04 | Phép toán sai kiểu | Cộng, nhân, `>`, `>=`, `==` |
| B2_E05 | Điều kiện sai kiểu | if, do/while và for phải nhận bool |
| B2_E06 | Biến thoát scope | Block, nhánh, for và do/while |
| B2_E07 | Nhiều lỗi semantic | Tiếp tục báo lỗi độc lập và hạn chế lỗi dây chuyền |

Các file trong `tests/expected/` là oracle của suite: `ast/` cho cấu trúc AST, `tac/` cho TAC, `output/` cho stdout của JVM và `errors/` cho stderr cùng vị trí/nguyên nhân lỗi. Mỗi ca được in `PASS` hoặc `FAIL`; khi khác expected, runner hiển thị diff.
