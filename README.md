# UPL Compiler — Assignment 02

Compiler UPL viết bằng C, Flex và Bison. Hoàn thành Requirement 1–3: kiểm tra ngữ nghĩa, TAC và sinh Java bytecode qua Jasmin.

## Cấu trúc

| Đường dẫn | Nội dung |
| --- | --- |
| `src/frontend/` | Lexer, parser, AST, bảng ký hiệu và kiểm tra ngữ nghĩa |
| `src/ir/` | Quadruple và sinh TAC |
| `src/backend/` | Chuyển TAC thành mã Jasmin |
| `src/main.c` | Luồng biên dịch và CLI |
| `tests/` | Ca hợp lệ và ca lỗi |
| `examples/` | Chương trình UPL mẫu |
| `build.sh` | Biên dịch UPL thành Java `.class` |

## Build và chạy

Cần GCC, Flex, Bison, Make, Java và Jasmin Assembler (`jasmin` trong PATH).

```sh
./build.sh examples/control_flow.upl
./upl examples/control_flow.upl
java -cp . control_flow
sh tests/run.sh
sh tests/jvm/run.sh
make clean
```

`build.sh file.upl [output-dir]` tạo `.class` cùng tên với file nguồn; thư mục mặc định là thư mục hiện tại. Chạy `upl file.upl` sẽ luôn ghi `.tac` và `.j` vào `build/`. `make clean` xóa compiler, thư mục `build/` và file `.class` ở thư mục gốc. Lỗi được in lên stderr. Exit code: `0` thành công, `1` có lỗi từ vựng/cú pháp/ngữ nghĩa, `2` lỗi tham số hoặc ghi output.

## Trạng thái yêu cầu

- **Requirement 1:** Bảng ký hiệu lưu tên, kiểu, scope, vị trí khai báo. Kiểm tra khai báo trước khi dùng, khai báo trùng scope, kiểu của phép toán, gán, điều kiện và `print`; tiếp tục báo nhiều lỗi ngữ nghĩa.
- **Requirement 2:** TAC nội bộ dạng quadruple, có toán hạng mang kiểu và mã biến riêng. Hỗ trợ khai báo, gán, phép toán, nhãn, nhảy, nhảy theo điều kiện và `print`; mỗi lần chạy compiler đều ghi TAC vào `build/`.
- **Requirement 3:** Backend đọc quadruple và ghi mã Jasmin để assembler tạo `.class`. Biến và temporary được ánh xạ vào local slot riêng; hỗ trợ `int`, `bool`, nhánh, vòng lặp và `print`.
