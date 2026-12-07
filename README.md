# UPL Compiler — Assignment 02

Compiler UPL viết bằng C, Flex và Bison. Đã hoàn thành Requirement 1 (semantic analysis) và Requirement 2 (TAC); Requirement 3 (JVM bytecode) là bước tiếp theo.

## Cấu trúc

| Đường dẫn | Nội dung |
| --- | --- |
| `src/frontend/` | Lexer, parser, AST, bảng ký hiệu và kiểm tra ngữ nghĩa |
| `src/ir/` | Quadruple và sinh TAC |
| `src/main.c` | Luồng biên dịch và CLI |
| `tests/` | Ca hợp lệ và ca lỗi |
| `examples/` | Chương trình mẫu và TAC tương ứng |
| `docs/architecture.md` | Kiến trúc, quy tắc kiểu, biểu diễn TAC |

## Build và chạy

Cần GCC, Flex, Bison và Make.

```sh
make
./upl examples/control_flow.upl
./upl --tac examples/control_flow.upl > output.tac
sh tests/run.sh
```

Chế độ thường in AST, TAC và tổng lỗi. `--tac` chỉ in TAC lên stdout khi chương trình hợp lệ, nên có thể chuyển hướng thẳng ra file. Lỗi được in lên stderr. Exit code: `0` thành công, `1` có lỗi từ vựng/cú pháp/ngữ nghĩa, `2` lỗi tham số hoặc mở file. Có thể đọc chương trình từ stdin khi không truyền tên file.

## Trạng thái yêu cầu

- **Requirement 1:** Bảng ký hiệu lưu tên, kiểu, scope, vị trí khai báo. Kiểm tra khai báo trước khi dùng, khai báo trùng scope, kiểu của phép toán, gán, điều kiện và `print`; tiếp tục báo nhiều lỗi ngữ nghĩa.
- **Requirement 2:** TAC nội bộ dạng quadruple, có toán hạng mang kiểu và mã biến riêng. Hỗ trợ khai báo, gán, phép toán, nhãn, nhảy, nhảy theo điều kiện và `print`; xuất dạng văn bản bằng `--tac`.
- **Requirement 3:** Chưa triển khai JVM bytecode. Backend sẽ đọc trực tiếp quadruple trong `src/ir/tac.h`.

Quy tắc và ví dụ TAC được mô tả trong [docs/architecture.md](docs/architecture.md).
