# UPL Compiler (Flex + Bison)

Triển khai UPL compiler

## Thành phần
- `src/lexer.l`: lexer Flex; nhận diện keyword, ID theo `[A-Za-z]+[0-9]*`, literal nguyên trong miền `int`, toán tử và dấu phân cách; bỏ qua whitespace và comment `//`, `/*...*/`; ghi nhận lỗi từ vựng kèm vị trí.
- `src/parser.y`: parser Bison theo CFG, bao gồm khai báo, gán, block, if/then[/else], do/while, for theo dạng `for(init; condition; update) { ... }`, print, biểu thức so sánh và số học với `*` ưu tiên hơn `+`.
- `src/ast.[ch]`: nút AST và in cây.
- `src/semantic.[ch]`: bảng ký hiệu và kiểm tra ngữ nghĩa trên AST.
- `test/`: chương trình hợp lệ và các ca lỗi từ vựng/cú pháp/nhiều lỗi.

## Yêu cầu môi trường
GCC, Flex và Bison.

## Build và chạy
```sh
make
./upl test/valid/T03_expressions_ast.upl
./upl test/multiline_errors/T16_multiple_syntax_errors.upl
```
Exit code `0` khi không có lỗi; `1` khi có lỗi từ vựng, cú pháp hoặc ngữ nghĩa; `2` khi lỗi tham số hoặc mở file. AST chỉ được in khi không có lỗi.

## BTL02 - Requirement 1: Semantic Analysis

Bảng ký hiệu lưu tên, kiểu (`int`/`bool`), mã scope và vị trí khai báo. Mỗi `{ ... }` tạo scope riêng; `for` có thêm scope bao cả init, condition, update và thân vòng lặp. Biến ở scope trong được phép che biến cùng tên ở scope ngoài.

Quy tắc kiểu: `+`, `*`, `>`, `>=` nhận hai `int`; `==` nhận hai toán hạng cùng kiểu; các phép so sánh trả về `bool`. Khởi tạo và gán phải đúng kiểu biến. Điều kiện `if`, `while`, `for` phải là `bool`; `print` nhận cả `int` và `bool`. Biến cần được khai báo trước khi dùng; không được khai báo trùng trong cùng scope. Trình biên dịch báo nhiều lỗi ngữ nghĩa trong một lần chạy khi AST hợp lệ.

Các ca kiểm thử Requirement 1:

| Tệp | Kết quả mong đợi và thực tế |
| --- | --- |
| `test/semantic/valid_scopes.upl` | 0 lỗi, exit 0 |
| `test/semantic/invalid_declarations.upl` | 3 lỗi (trùng khai báo, 2 biến chưa khai báo), exit 1 |
| `test/semantic/invalid_scopes.upl` | 3 lỗi (biến ngoài scope), exit 1 |
| `test/semantic/invalid_types.upl` | 8 lỗi kiểu, exit 1 |

Chạy: `for f in test/semantic/*.upl; do echo "$f"; ./upl "$f"; done`

## Kiểm thử hàng loạt
```sh
for f in test/valid/*.upl; do echo "=== $f"; ./upl "$f"; done
for f in test/syntax_errors/*.upl test/lexical_errors/*.upl test/multiline_errors/*.upl; do echo "=== $f"; ./upl "$f"; done
```

## Ghi chú / giả định
1. BTL01-2026 chỉ nói có `for`, không quy định cú pháp cụ thể; dùng dạng phổ biến `for(init; condition; update) { ... }` như CFG đề xuất.
2. `Condition` theo CFG là biểu thức so sánh hoặc ID đơn.
3. Bison error recovery đồng bộ tại câu lệnh hoặc `;`/`}` để có thể báo nhiều lỗi trong một lần chạy.
