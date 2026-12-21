# UPL Compiler

Trình biên dịch UPL. Chương trình viết bằng C, Flex và Bison phân tích từ vựng, cú pháp và ngữ nghĩa; sinh mã trung gian ba địa chỉ (TAC); sau đó dịch TAC sang Jasmin để tạo Java bytecode chạy trên JVM.

## Yêu cầu môi trường

| Công cụ | Dùng cho |
| --- | --- |
| GCC | Biên dịch compiler C `upl`. |
| Make | Chạy các bước build trong `Makefile`. |
| Flex | Sinh lexer từ `src/frontend/lexer.l`. |
| Bison | Sinh parser từ `src/frontend/parser.y`. |
| Java | Chạy bytecode trên JVM. |
| Jasmin Assembler (`jasmin`) | Lắp ráp mã `.j` thành file `.class`. |


## Bắt đầu nhanh

Chạy từ thư mục gốc của dự án:

```sh
make
./upl examples/control_flow.upl
java -cp examples control_flow
```


## Ngôn ngữ UPL được hỗ trợ

Chương trình nằm trong `begin ... end`. UPL có hai kiểu `int` và `bool`, khai báo biến, gán, `print`, khối `{ ... }`, `if ... then ... else`, `do ... while` và `for`. Biểu thức hỗ trợ `+`, `*`, `>`, `>=`, `==` và dấu ngoặc. Biến phải được khai báo trước khi dùng; có thể khai báo lại tên ở scope con nhưng không được trùng trong cùng scope. Biến chưa gán có giá trị mặc định `0` (`int`) hoặc `false` (`bool`).

Ví dụ hoàn chỉnh nằm ở [`examples/control_flow.upl`](examples/control_flow.upl).

Khi biên dịch file UPL hợp lệ về cú pháp, compiler sinh thêm file `.ast` cùng thư mục. File này hiển thị cây cú pháp trừu tượng theo dạng thụt lề; nó được tạo cả khi chương trình có lỗi ngữ nghĩa để tiện kiểm tra cấu trúc đã phân tích.

## Cấu trúc dự án

| Đường dẫn | Vai trò |
| --- | --- |
| `src/common/` | Diagnostics dùng chung giữa frontend và compiler. |
| `src/frontend/` | Lexer, parser, AST và kiểm tra ngữ nghĩa. |
| `src/ir/` | Biểu diễn quadruple và sinh TAC. |
| `src/backend/` | Dịch TAC sang Jasmin. |
| `src/main.c` | Điều phối quá trình biên dịch. |
| `tests/` | Chương trình hợp lệ, ca lỗi và kiểm thử JVM. |

## Kiểm thử và dọn dẹp

```sh
sh tests/run.sh
make clean
```
