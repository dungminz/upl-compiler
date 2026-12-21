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
./run.sh examples/control_flow.upl
```

Có thể chỉ tạo các file đầu ra, không thực thi:

```sh
./run.sh --build examples/control_flow.upl output
```


## Dùng compiler trực tiếp

```sh
make
./upl --check examples/control_flow.upl
./upl --tac examples/control_flow.upl > examples/control_flow.tac
./upl --jasmin examples/control_flow.upl > examples/UplMain.j
jasmin -d examples examples/UplMain.j
java -cp examples UplMain
```

| Chế độ | Kết quả |
| --- | --- |
| `--check` | Kiểm tra từ vựng, cú pháp và ngữ nghĩa; in tổng số lỗi ra stdout. |
| `--tac` | In TAC ra stdout khi chương trình hợp lệ. |
| `--jasmin` | In mã Jasmin cho class `UplMain` ra stdout khi chương trình hợp lệ. |


## Ngôn ngữ UPL được hỗ trợ

Chương trình nằm trong `begin ... end`. UPL có hai kiểu `int` và `bool`, khai báo biến, gán, `print`, khối `{ ... }`, `if ... then ... else`, `do ... while` và `for`. Biểu thức hỗ trợ `+`, `*`, `>`, `>=`, `==` và dấu ngoặc. Biến phải được khai báo trước khi dùng; có thể khai báo lại tên ở scope con nhưng không được trùng trong cùng scope. Biến chưa gán có giá trị mặc định `0` (`int`) hoặc `false` (`bool`).

Ví dụ hoàn chỉnh nằm ở [`examples/control_flow.upl`](examples/control_flow.upl).

## Cấu trúc dự án

| Đường dẫn | Vai trò |
| --- | --- |
| `src/frontend/` | Lexer, parser, AST và kiểm tra ngữ nghĩa. |
| `src/ir/` | Biểu diễn quadruple và sinh TAC. |
| `src/backend/` | Dịch TAC sang Jasmin. |
| `src/main.c` | Điều phối các chế độ CLI. |
| `tests/` | Chương trình hợp lệ, ca lỗi và kiểm thử JVM. |
| `run.sh` | Build, lắp ráp class và tùy chọn chạy trên JVM. |

## Kiểm thử và dọn dẹp

```sh
sh tests/run.sh
make clean
```
