# UPL Lexer/Parser/AST/semantic checker (Flex + Bison)

Triển khai UPL compiler

## Thành phần
- `src/lexer.l`: lexer Flex; nhận diện keyword, ID theo `[A-Za-z]+[0-9]*`, literal nguyên trong miền `int`, toán tử và dấu phân cách; bỏ qua whitespace và comment `//`, `/*...*/`; ghi nhận lỗi từ vựng kèm vị trí.
- `src/parser.y`: parser Bison theo CFG, bao gồm khai báo, gán, block, if/then[/else], do/while, for theo dạng `for(init; condition; update) { ... }`, print, biểu thức so sánh và số học với `*` ưu tiên hơn `+`.
- `src/ast.[ch]`: nút AST và in cây.
- `src/semantic.c`: bảng ký hiệu theo scope; phát hiện biến chưa khai báo, khai báo trùng trong cùng scope, sai kiểu ở khai báo/gán, toán tử số học và so sánh.
- `test/`: chương trình hợp lệ và các ca lỗi từ vựng/cú pháp/ngữ nghĩa/nhiều lỗi.

## Yêu cầu môi trường
GCC, Flex và Bison.

## Build và chạy
```sh
make
./upl test/valid/T03_expressions_ast.upl
./upl test/semantic_errors/T13_undeclared_variable.upl
./upl test/multiline_errors/T16_multiple_syntax_errors.upl
```
Exit code `0` khi không có lỗi từ vựng/cú pháp/ngữ nghĩa; `1` khi có lỗi; `2` khi lỗi tham số hoặc mở file. Phân tích ngữ nghĩa chỉ chạy khi không có lỗi từ vựng/cú pháp.

## Kiểm thử hàng loạt
```sh
for f in test/valid/*.upl; do echo "=== $f"; ./upl "$f"; done
for f in test/syntax_errors/*.upl test/lexical_errors/*.upl test/semantic_errors/*.upl test/multiline_errors/*.upl; do echo "=== $f"; ./upl "$f"; done
```

## Ghi chú / giả định
1. BTL01-2026 chỉ nói có `for`, không quy định cú pháp cụ thể; dùng dạng phổ biến `for(init; condition; update) { ... }` như CFG đề xuất.
2. `Condition` theo CFG là biểu thức so sánh hoặc ID đơn. Bộ kiểm tra ngữ nghĩa yêu cầu điều kiện có kiểu `bool`, `>` và `>=` nhận toán hạng `int`, `==` yêu cầu hai toán hạng cùng kiểu.
3. Scope: chương trình có scope gốc; mỗi block tạo scope con; biến phải được khai báo trước khi dùng; tên được phép tái sử dụng ở scope con.
4. Bison error recovery đồng bộ tại câu lệnh hoặc `;`/`}` để có thể báo nhiều lỗi trong một lần chạy. Khi lexer hoặc parser có lỗi, chương trình không chạy phân tích ngữ nghĩa trên AST chưa hoàn chỉnh.
5. Các test được dựng theo CFG hiện có. Chúng là bộ test triển khai tham khảo, không phải nội dung được trích từ file `UPL_CFG.pdf` (file đó không có trong các tệp đính kèm hiện khả dụng).
