# Test case CN 8 (thêm BankAccount) và CN 9 (xoá BankAccount)

Ứng với Test 08 và Test 09 của đề.

- **Người phụ trách: K26DTCN028 – Ngô Đình Tài.** Khôi (K26DTCN100) viết và chạy hộ ngày 29/11/2026 cho kịp hạn nộp.
- Chạy trên `main` commit `33605f6`, đã gộp PR #10, #11, #12.
- Môi trường: g++ `-std=c++11`, Linux. Chương trình chạy qua pseudo-terminal nên màn hình có cả chữ người gõ.
- Ảnh kết quả: `tests/anh/TC08-01.png` … `TC09-03.png`. Ảnh lấy từ đầu ra thật của lần chạy này. **Đây không phải ảnh chụp Dev-C++**, cần thì chụp lại trên Windows.
- Dữ liệu ban đầu: `accounttypes.txt`, `bankaccounts.txt` mẫu trên `main`.
  - AccountType: T01 Savings, T02 Checking, T03 Student.
  - BankAccount: A01–A04. A01 và A04 cùng loại Savings.

## 1. Test 08 – Thêm BankAccount (CN 8)

| Mã | Mục đích | Điều kiện đầu | Các bước | Kết quả mong đợi | Thực tế | Đạt? |
|---|---|---|---|---|---|---|
| TC08-01 | Mã tài khoản trùng, kể cả khác hoa/thường | Dữ liệu mẫu | 1. Chọn `8`, loại `T01`<br>2. accountID nhập `A01`, rồi `a01`<br>3. Nhập `A05` và các trường hợp lệ | Báo trùng mỗi lần, cho nhập lại. Mã mới thì thêm được | 2 lần `[Error] ID already exists. Please try again.`, sau đó `BankAccount added.` | ✅ |
| TC08-02 | Tham chiếu AccountType không tồn tại | Dữ liệu mẫu | 1. Chọn `8`<br>2. Loại nhập `T99`, rồi `abc`<br>3. Chọn lại `T02`, nhập tiếp hợp lệ | Báo không tìm thấy loại, hiện lại bảng loại để chọn lại | 2 lần `[Error] AccountType ID not found. Please try again.` kèm bảng loại, sau đó `BankAccount added.` | ✅ |
| TC08-03 | Tên rỗng hoặc có dấu phẩy; số dư âm hoặc không phải số | Dữ liệu mẫu | 1. Chọn `8`, `T01`, `A05`<br>2. ownerName nhập (rỗng), rồi `Nguyen, Moi`, rồi `Nguyen Moi`<br>3. balance nhập `-5`, `abc`, `nan`, `0x10`, rồi `1000000` | Mỗi giá trị sai đều bị báo lỗi và cho nhập lại | `Input cannot be empty`, `Input cannot contain commas`, `Value must be greater than or equal to 0`, rồi 3 lần `Invalid number format` (`abc`, `nan`, `0x10`). Sau đó `BankAccount added.` | ✅ |
| TC08-04 | Thêm hợp lệ: sắp đúng chỗ, lưu được, mở lại vẫn còn | Dữ liệu mẫu | 1. Chọn `8`, nhập `T03`, `A05`, `Hoang Em`, `AC10005`, `2500000`<br>2. Chọn `6`, `11`, `0`<br>3. Chạy lại, chọn `6` | A05 nằm trong nhóm Student, sau A03. File có dòng A05. Lần chạy sau vẫn còn A05 | CN 6: `A02` Checking → `A01`, `A04` Savings → `A03`, `A05` Student (`Total: 5`). File có dòng `A05, T03, Hoang Em, AC10005, 2500000.00`. Chạy lại vẫn đủ 5 tài khoản | ✅ |
| TC08-05 | Chưa có AccountType nào | Hai file chỉ có dòng tiêu đề | Chọn `8` | Báo phải thêm AccountType trước, quay về menu | `Error: No AccountType available. Please add one first.` rồi hiện lại menu | ✅ |

## 2. Test 09 – Xoá BankAccount (CN 9)

| Mã | Mục đích | Điều kiện đầu | Các bước | Kết quả mong đợi | Thực tế | Đạt? |
|---|---|---|---|---|---|---|
| TC09-01 | Mã không tồn tại; mã rỗng | Dữ liệu mẫu | 1. Chọn `9`, nhập `A99`<br>2. Chọn `9`, nhập (rỗng), rồi `A99` | Báo không tìm thấy, danh sách không đổi | `Error: accountID A99 not found.` (2 lần), `[Error] Input cannot be empty. Please try again.` | ✅ |
| TC09-02 | Xoá mã có thật (gõ chữ thường), lưu, mở lại | Dữ liệu mẫu | 1. Chọn `9`, nhập `a03`<br>2. Chọn `6`, `11`, `0`<br>3. Chạy lại, chọn `6` | A03 bị xoá. File và lần chạy sau không còn A03 | `BankAccount a03 removed.`; CN 6 còn A02, A01, A04 (`Total: 3`). File còn 3 dòng, chạy lại vẫn 3 tài khoản | ✅ (chỉ có điều thông báo in lại đúng chữ người gõ là `a03`, không in mã gốc `A03`) |
| TC09-03 | Xoá rồi thoát không lưu thì file không đổi | Dữ liệu mẫu | 1. Chọn `9`, nhập `A02`<br>2. Chọn `0`, trả lời `n`, chọn `6`<br>3. Chọn `0`, trả lời `y` | Cảnh báo còn thay đổi chưa lưu. Trả lời `n` thì quay về menu, A02 đã mất khỏi danh sách. Trả lời `y` thì thoát, **file không đổi** | `Warning: you have unsaved changes [BankAccounts: use 11].` CN 6 còn A01, A04, A03. md5 của `bankaccounts.txt` trước và sau giống nhau (`0bcc2f3d8978…`) | ✅ |

**Tổng: 8/8 test đạt.**

## 3. Ghi chú cho người review

- CN 8 không kiểm tra trùng `accountNumber`: hai tài khoản có thể có cùng số tài khoản. Đề không ghi rõ ràng buộc này, nên chưa sửa.
- CN 9 xoá ngay, không hỏi xác nhận và không kiểm tra số dư. Slide cũ ghi "từ chối xoá khi số dư > 0", nhưng code không làm vậy, và Khôi đã sửa slide ngày 28/11.
