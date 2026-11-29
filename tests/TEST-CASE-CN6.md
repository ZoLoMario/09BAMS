# Test case CN 6 – List all BankAccounts sorted by typeName (Test 06 của đề)

- Người viết, người chạy: K26DTCN107 – Nguyễn Thanh Phong. Ngày viết: 26/11/2026. Ngày chạy: 29/11/2026.
- Build bằng g++ của Dev-C++ (đã thử cả g++ 4.9.2), nhập liệu qua stdin. Mỗi test chạy trên một bản sao dữ liệu mẫu riêng. Kết quả bên dưới là lần chạy lại sau khi sửa 2 lỗi phát hiện ở lần chạy đầu (chi tiết ở mục 3): `Utils.h` thiếu `#include <stdexcept>` nên g++ 4.9.2 không build được; tên loại dài in dính liền vào tên chủ tài khoản.
- Dữ liệu ban đầu: `accounttypes.txt`, `bankaccounts.txt` mẫu (T01 Savings, T02 Checking, T03 Student; A01, A04 cùng loại Savings).
- Hàm liên quan: `BankAccount::compareTo`, `operator<`, `screenString`, `screenHeader`; `BankAccountList::sortAccounts` (`std::sort`), `listBankAccounts`.
- Mỗi test bắt đầu lại từ dữ liệu mẫu (chạy lại chương trình, **không** chọn `11` lưu file).

## 1. Test case

| Mã | Mục đích | Điều kiện đầu | Các bước | Kết quả mong đợi | Thực tế | Đạt? |
|---|---|---|---|---|---|---|
| TC06-01 | Hiển thị dữ liệu mẫu, sắp xếp theo typeName, trùng typeName thì theo ID (**Test 06 của đề**) | Dữ liệu mẫu | 1. Chạy chương trình<br>2. Chọn `6` | Bảng có tiêu đề cột, các cột thẳng hàng. Thứ tự: `A02` (Checking), `A01`, `A04` (Savings), `A03` (Student). Cuối bảng `Total: 4 account(s).` Xem bảng đầy đủ ở mục 2 | Giống hệt bảng ở mục 2: `A02`, `A01`, `A04`, `A03`, các cột thẳng hàng, `Total: 4 account(s).` | ✅ |
| TC06-02 | Trùng typeName: tài khoản mới thêm có ID nhỏ hơn phải đứng đầu nhóm | Dữ liệu mẫu | 1. Chọn `8`, chọn loại `T01`, nhập `A00`, `Hoang Em`, `AC10000`, `1000000`<br>2. Chọn `6` | Nhóm Savings theo thứ tự `A00`, `A01`, `A04` (A00 thêm sau nhưng đứng trước). `Total: 5 account(s).` | `A02`, `A00`, `A01`, `A04`, `A03`; nhóm Savings là `A00`, `A01`, `A04`. `Total: 5 account(s).` | ✅ |
| TC06-03 | So sánh typeName không phân biệt hoa/thường | Dữ liệu mẫu | 1. Chọn `2`, nhập `T04`, `basic`, `VND`, `0.01`<br>2. Chọn `8`, chọn loại `T04`, nhập `A05`, `Vo Gia`, `AC10005`, `200000`<br>3. Chọn `6` | `A05` (basic) đứng **đầu** bảng, trước `A02` (Checking). Nếu so sánh phân biệt hoa/thường thì `Checking` sẽ đứng trước `basic`, vì `'C'` (67) < `'b'` (98) | `A05` (basic) đứng đầu, tiếp theo `A02` (Checking), `A01`, `A04`, `A03` | ✅ |
| TC06-04 | Sắp xếp lại sau khi sửa BankAccount (CN 10) | Dữ liệu mẫu | 1. Chọn `10`, nhập `A03`, giữ mã `A03`, chọn loại `T02`, nhập `Le Chi`, `AC10003`, `800000`<br>2. Chọn `6` | Nhóm Checking có `A02`, `A03`; không còn nhóm Student. Thứ tự: `A02`, `A03`, `A01`, `A04` | `A02`, `A03` (Checking), `A01`, `A04` (Savings); không còn nhóm Student. `Total: 4 account(s).` | ✅ |
| TC06-05 | Sắp xếp lại sau khi đổi tên AccountType (CN 4) | Dữ liệu mẫu | 1. Chọn `4`, nhập `T01`, giữ mã `T01`, nhập `Basic Savings`, `VND`, `0.045`<br>2. Chọn `6` | `A01`, `A04` hiện loại `Basic Savings` và chuyển lên **đầu** bảng. Thứ tự: `A01`, `A04`, `A02`, `A03`. Các cột thẳng hàng | `A01`, `A04` (Basic Savings), `A02`, `A03`; các cột thẳng hàng (`Basic Savings   Nguyen An`). Lần chạy đầu tên loại dính liền tên chủ (`Basic SavingsNguyen An`), đã sửa (lỗi 2 ở mục 3) | ✅ |
| TC06-06 | File nạp vào không theo thứ tự vẫn hiển thị đúng thứ tự | Sửa `bankaccounts.txt` cho các dòng theo thứ tự `A04`, `A03`, `A02`, `A01` | 1. Chạy chương trình<br>2. Chọn `6` | Thứ tự giống TC06-01: `A02`, `A01`, `A04`, `A03` | `A02`, `A01`, `A04`, `A03`, giống TC06-01 | ✅ |
| TC06-07 | Danh sách rỗng | Đổi tên `bankaccounts.txt` thành `bankaccounts.bak` | 1. Chạy chương trình<br>2. Chọn `6` | Báo `Error: cannot open bankaccounts.txt. ...` khi khởi động; CN 6 in `No bank accounts.`, chương trình không dừng | Khởi động báo `Error: cannot open bankaccounts.txt. Starting with an empty BankAccount list.` và `Loaded 3 account type(s) and 0 bank account(s).`; CN 6 in `No bank accounts.`, chương trình chạy tiếp tới khi chọn `0` | ✅ |
| TC06-08 | Số dư lớn và số lẻ hiển thị dạng số thường | Dữ liệu mẫu | 1. Chọn `8`, chọn loại `T02`, nhập `A06`, `Do Hai`, `AC10006`, `123456789.5`<br>2. Chọn `6` | Dòng `A06` có số dư `123456789.50 VND`, không phải dạng `1.23457e+08`; cột số dư căn phải thẳng hàng | `A06     Checking        Do Hai                  AC10006           123456789.50 VND`: không có dạng `e+08`, cột số dư thẳng hàng với các dòng khác | ✅ |

## 2. Kết quả mong đợi đầy đủ của TC06-01

```
--- BANK ACCOUNTS (ID | typeName | owner | number | balance) ---
ID      Type            Owner                   Number                 Balance Currency
---------------------------------------------------------------------------------------
A02     Checking        Tran Binh               AC10002             3000000.00 VND
A01     Savings         Nguyen An               AC10001            12000000.00 VND
A04     Savings         Pham Dung               AC10004             5000000.00 VND
A03     Student         Le Chi                  AC10003              800000.00 VND
Total: 4 account(s).
```

## 3. Ghi chú và lỗi phát hiện

| STT | Lỗi | Hiện tượng | Nguyên nhân | Cách sửa | Trạng thái |
|---|---|---|---|---|---|
| 1 | Thiếu `#include <stdexcept>` trong `Utils.h` | Build bằng g++ 4.9.2 (Dev-C++ bản cũ) báo lỗi `Utils.h:68: 'invalid_argument' is not a member of 'std'` và không tạo được file `.exe`. Dev-C++ bản mới vẫn build được bình thường | `Utils.h` dùng `std::invalid_argument` (khai báo trong `<stdexcept>`) nhưng không include `<stdexcept>`. g++ bản mới tình cờ kéo `<stdexcept>` vào qua `<iostream>`/`<string>`, g++ 4.9.2 thì không | Thêm `#include <stdexcept>` vào đầu `Utils.h` | ✅ Đã sửa 29/11 |
| 2 | Tên loại tài khoản dài in dính liền vào tên chủ tài khoản ở CN 6 | TC06-05: đổi tên loại thành `Basic Savings` (13 ký tự), bảng in `Basic SavingsNguyen An`, các cột sau bị lệch | Cột Type chỉ rộng 12 ký tự. `std::setw` chỉ thêm dấu cách cho đủ độ rộng, không cắt chuỗi, nên tên loại từ 12 ký tự trở lên không còn dấu cách nào ngăn với cột Owner | `BankAccount.cpp`: thêm hàm `printColumn` luôn in 1 dấu cách sau mỗi cột (dùng cho `screenString` và `screenHeader`); nới cột Type 12 → 16, cột Owner 22 → 24 ký tự | ✅ Đã sửa 29/11 |

- accountID được so sánh theo chuỗi, nên `A10` đứng trước `A9`. Dữ liệu mẫu dùng mã đủ 2 chữ số (`A01`, `A02`, …) nên không bị ảnh hưởng.
- Giá trị dài hơn cột (`typeName` > 15 ký tự, `ownerName` > 23 ký tự) vẫn in đủ, các cột vẫn cách nhau ít nhất 1 dấu cách nhưng dòng đó sẽ lệch sang phải. Tên tiếng Việt có dấu (UTF-8) cũng có thể lệch cột trên console.

## 4. Tổng hợp

| Nhóm | Số test | Đạt |
|---|---|---|
| CN 6 | 8 | 8/8 (29/11, chạy lại sau khi sửa 2 lỗi ở mục 3) |
