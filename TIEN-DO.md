# Tiến độ Nhóm 7 – Topic 09

> **Cập nhật lần cuối:** 29/11/2026, Phong (chạy Test 06)
> **Mốc:** họp lần 2 / code freeze **22/11 20h00** · họp lần 3 / demo thử **28/11 20h00** · nộp bài **29/11** (hạn chót 30/11)
> Cách cập nhật file này: xem mục [Theo dõi tiến độ](README.md#theo-dõi-tiến-độ) trong README.

**Trạng thái:** ✅ Xong · 👀 Chờ review/duyệt · 🔄 Đang làm · ⏳ Chưa tới hạn · ⚠️ Quá hạn

## Tổng quan

| Giai đoạn | Thời gian | Phụ trách | Trạng thái |
|---|---|---|---|
| GĐ1 Phân tích yêu cầu | 11/11 – 13/11 | Hanh (duyệt: Phong) | 🔄 |
| GĐ2 Thiết kế (UML, file txt, repo) | 13/11 – 15/11 | Hanh, Trung (duyệt: Phong) | 👀 |
| GĐ3 Lập trình | 15/11 – **22/11** | Cả nhóm (review chéo) | 🔄 |
| GĐ4 Kiểm thử & sửa lỗi | 21/11 – 25/11 | Trung + cả nhóm (duyệt: Khánh) | ⏳ |
| GĐ5 Báo cáo & slide | 23/11 – 27/11 | Đạt tổng hợp (duyệt: Hanh, Tài) | ⏳ |
| GĐ6 Demo thử & nộp | 27/11 – 29/11 | Khôi + cả nhóm | ⏳ |

## Việc từng người

| # | Việc | Người làm | Duyệt | Hạn | Trạng thái | Sản phẩm / ghi chú |
|---|---|---|---|---|---|---|
| 1.1 | Phân tích 11 chức năng, ràng buộc, giả mã | Hanh | Phong | 13/11 | 🔄 | Bản đầu: Drive `1.Document/Nhom_7_Phan_tich_yeu_cau_Hanh.docx`. Đang rà lại theo menu 11 chức năng của đề |
| 2.1 | UML Class Diagram 6 class | Hanh | Phong | 14/11 | 👀 | Hanh gửi nhóm Zalo 19/11, đã đưa vào [`docs/Nhom_7_UML_Class_Diagram.png`](docs/Nhom_7_UML_Class_Diagram.png). Chờ Phong duyệt |
| 2.2 | Chốt chữ ký hàm, file `.h` | Hanh | | 15/11 | ✅ | Có trên `main` |
| 2.3 | `accounttypes.txt`, `bankaccounts.txt` | Trung | | 15/11 | 👀 | Trên `main` đã dùng dữ liệu mẫu của đề (PR #1), chờ Trung xác nhận |
| 2.4 | Repo GitHub | Khôi | | 15/11 | ✅ | Đủ 7 thành viên |
| 3.1 | `AccountType`; CN 1, 5 | Khánh | Trung | 19/11 | 👀 | Đã gộp vào `main` ([PR #3](https://github.com/ZoLoMario/09BAMS/pull/3), 20/11), đã sửa `toString()` giữ đủ chữ số lãi suất. **Chờ Trung duyệt**: chưa có review trên PR, "Ngay duyet" còn trống ở `AccountType.cpp/.h` và hàm CN 1, CN 5 trong `AccountTypeList.cpp` |
| 3.2 | CN 2–4, `getUserChoice` | Hanh | Khánh | 19/11 | ✅ | Khôi sửa hộ `searchID` không phân biệt hoa/thường ([PR #7](https://github.com/ZoLoMario/09BAMS/pull/7), 25/11). Khánh duyệt 27/11: 5 hàm trong `AccountTypeList.cpp` **Đạt**, có 1 góp ý nhỏ ở `getUserChoice` (hết đầu vào thì lặp vô hạn) |
| 3.3 | `BankAccount`; CN 6 | Phong | Hanh | 19/11 | 👀 | Đã có `operator<`, `screenString()`/`screenHeader()`. Khôi duyệt `BankAccount.cpp/.h`, `sortAccounts` thay Hanh (25/11): Đạt. Còn chờ duyệt `listBankAccounts` |
| 3.4 | CN 7, CN 11 | Đạt | Phong | 20/11 | 🔄 | Còn: tìm theo **một phần** typeName; `saveToFile` ghi số dư dạng thường (không `e+07`) |
| 3.5 | CN 8–9 | Tài | Đạt | 20/11 | ✅ | |
| 3.6 | Kiểm tra lỗi khi nạp file | Khôi | Tài | 20/11 | ✅ | Đã gộp vào `main` ([PR #1](https://github.com/ZoLoMario/09BAMS/pull/1), 18/11). Tài vẫn review và điền phần duyệt trong comment |
| 3.7 | CN 10; `BankAccountManager`/`main()` | Khôi | Tài | 22/11 | ✅ | Đã gộp vào `main` (PR #1). Menu đủ 11 chức năng + 0 Exit |
| 3.8 | Mở rộng: nạp/rút, lãi | Khôi | Tài | 22/11 | ✅ | Đã gộp vào `main` (PR #1), menu 12–14 |
| 3.9 | `Menu` template, nhập an toàn, ngoại lệ | Trung | Khôi | 17/11 | 🔄 | `Utils.h` đã có; còn `Menu` template (`int_getChoice`/`ref_getChoice`) |
| 3.10 | Comment đầu tệp/hàm đúng mẫu (MSSV, người duyệt) | Cả nhóm | | 22/11 | 🔄 | Mỗi người sửa phần mình |
| 3.11 | **Code freeze**: Dev-C++ build không lỗi, đủ 11 chức năng | Khôi | Cả nhóm | **22/11** | ⏳ | |
| 4.1 | Bảng test case | Trung | | 22/11 | ⏳ | |
| 4.2 | Chạy test phần mình (bảng dưới) | Từng người | | 24/11 | 🔄 | |
| 4.3 | Tổng hợp lỗi, chụp ảnh 11 chức năng | Trung | Khánh | 25/11 | ⚠️ | Khánh chưa duyệt được: chưa có bảng tổng hợp lỗi và ảnh |
| 5.1 | Báo cáo Phần I–III, VIII–IX | Đạt | Hanh | 26/11 | 🔄 | |
| 5.2 | Báo cáo Phần IV–V | Hanh | Hanh | 25/11 | ⏳ | |
| 5.3 | Báo cáo Phần VI + hướng dẫn chạy | Khôi | Hanh | 25/11 | 🔄 | Mỗi người gửi Khôi mô tả hàm mình viết |
| 5.4 | Báo cáo Phần VII | Trung | Hanh | 25/11 | ⏳ | |
| 5.5 | Slide 6 trang | Đạt | Tài | 27/11 | ⏳ | |
| 6.1 | Demo thử, tập thuyết trình | Cả nhóm | | 28/11 | ⏳ | |
| 6.2 | Checklist, đánh giá đóng góp, nộp | Khôi, Đạt | Cả nhóm | 29/11 | ⏳ | |

## Họp và báo cáo tiến độ

| Việc | Ai | Hạn | Trạng thái |
|---|---|---|---|
| Họp lần 1: thống nhất kế hoạch, phân công | Cả nhóm | 13/11 | ✅ Có mặt 7/7 |
| Biên bản họp lần 1 (ghi kết quả, ảnh) | Đạt | 14/11 | 🔄 |
| Phiếu báo cáo tiến độ kỳ 1 | Từng người | 15/11 | ⚠️ |
| Phiếu báo cáo tiến độ kỳ 2 | Từng người | 22/11 | ⏳ |
| Họp lần 2: code freeze | Cả nhóm | 22/11 20h00 | ⏳ |
| Phiếu báo cáo tiến độ kỳ 3 | Từng người | 28/11 | ⏳ |
| Họp lần 3: demo thử | Cả nhóm | 28/11 20h00 | ⏳ |

## 11 chức năng theo đề

| CN | Chức năng | Người | Trạng thái |
|---|---|---|---|
| 1 | List all AccountTypes | Khánh | ✅ |
| 2 | Add a new AccountType | Hanh | ✅ |
| 3 | Search AccountType by ID | Hanh | ✅ |
| 4 | Update AccountType | Hanh | ✅ |
| 5 | Save AccountTypes | Khánh | ✅ |
| 6 | List BankAccounts sorted by typeName | Phong | ✅ |
| 7 | Search BankAccounts by partial typeName | Đạt | 🔄 |
| 8 | Add a new BankAccount | Tài | ✅ |
| 9 | Remove BankAccount by ID | Tài | ✅ |
| 10 | Update BankAccount by ID | Khôi | ✅ |
| 11 | Save BankAccounts | Đạt | 🔄 |
| 0 | Exit (không tự ghi đè) | Khôi | ✅ |

## 12 test case bắt buộc

| Test | Nội dung | Người chạy | Trạng thái |
|---|---|---|---|
| 01 | Nạp và hiển thị 3 AccountType | Khánh | ✅ 3/3 (Khánh chạy 27/11 trên `main` `49150ad`): [tests/TEST-CASE-CN1-CN5.md](tests/TEST-CASE-CN1-CN5.md). Ảnh Dev-C++: `tests/anh/TC01-*` (Khánh chụp) |
| 02 | Thêm AccountType: mã trùng, tên rỗng, số sai | Hanh | ✅ 3/3 (Khôi chạy hộ 25/11): [tests/TEST-CASE-CN2-CN4.md](tests/TEST-CASE-CN2-CN4.md). Ảnh Dev-C++: `tests/anh/TC02-*` (Trung chụp) |
| 03 | Tìm AccountType: ID có / không có | Hanh | ✅ 3/3 (Khôi chạy hộ 25/11). Ảnh Dev-C++: `tests/anh/TC03-*` (Trung chụp) |
| 04 | Sửa AccountType, xác nhận dữ liệu | Hanh | ✅ 3/3 (Khôi chạy hộ 25/11). Ảnh Dev-C++: `tests/anh/TC04-*` (Trung chụp) |
| 05 | Lưu accounttypes.txt, mở lại đối chiếu | Khánh | ✅ 2/2 (Khánh chạy 27/11, cùng file trên). Ảnh Dev-C++: `tests/anh/TC05-*` (Khánh chụp) |
| 06 | Sắp xếp theo typeName rồi ID (có typeName trùng) | Phong | ✅ 8/8 (Phong chạy 29/11): [tests/TEST-CASE-CN6.md](tests/TEST-CASE-CN6.md). Đã sửa 2 lỗi phát hiện khi chạy: (1) `Utils.h` thiếu `#include <stdexcept>` nên Dev-C++ bản cũ (g++ 4.9.2) không build được; (2) tên loại dài (vd `Basic Savings`) in dính liền tên chủ tài khoản trong bảng CN 6. Ảnh Dev-C++: `tests/anh/TC06-*` (Trung chụp) |
| 07 | Tìm theo một phần typeName: có / không có kết quả | Đạt | ✅ 9/9 (Đạt chạy 26/11 trên `d70f232`): [tests/TEST-CASE-CN7-CN11.md](tests/TEST-CASE-CN7-CN11.md). Khôi chạy lại TC07-01 → 05 trên `49150ad`: đúng, nhưng màn hình giờ là dạng bảng nên cần sửa cột "Thực tế" khi chụp ảnh Dev-C++. Ảnh Dev-C++: `tests/anh/TC07-*` (Trung chụp) |
| 08 | Thêm BankAccount: mã trùng, tham chiếu sai | Tài | ✅ 5/5 (Khôi chạy hộ 29/11 trên `33605f6`): [tests/TEST-CASE-CN8-CN9.md](tests/TEST-CASE-CN8-CN9.md). Ảnh `tests/anh/TC08-*.png` lấy từ đầu ra g++ trên Linux, không phải Dev-C++ |
| 09 | Xoá BankAccount: ID có / không có | Tài | ✅ 3/3 (Khôi chạy hộ 29/11, cùng file trên). Ảnh `tests/anh/TC09-*.png` (g++ Linux) |
| 10 | Cập nhật BankAccount: hợp lệ / không hợp lệ | Khôi | ✅ 6/6, chạy lại 25/11 trên `main`: [tests/TEST-CASE-CN10-CN12.md](tests/TEST-CASE-CN10-CN12.md). Ảnh Dev-C++: `tests/anh/TC10-*` (Trung chụp) |
| 11 | Lưu bankaccounts.txt, chạy lại, kiểm tra | Đạt | ✅ 7/7 (Đạt chạy 26/11, cùng file trên). Ảnh Dev-C++: `tests/anh/TC11-*` (Trung chụp) |
| 12 | Tệp thiếu, dòng sai định dạng | Khôi | ✅ 2/2 (cùng file trên). Ảnh Dev-C++: `tests/anh/TC12-*` (Trung chụp) |
| 12 | Menu nhập chữ thay vì số | Trung | ✅ TC12-03 (Khôi chạy 25/11, file trên). 29/11 Trung sửa `Menu::getChoice` và các hàm nhập trong `Utils.h` (PR #11). Ảnh: Trung |

## Checklist nộp bài (29/11)

- [ ] Mã nguồn C++ có `main()`, build được trên Dev-C++
- [ ] `accounttypes.txt`, `bankaccounts.txt`: đúng định dạng, mỗi file ít nhất 3 bản ghi
- [ ] UML Class Diagram (attributes, methods, visibility, relationships)
- [ ] `Nhom_7_Bao_cao.docx` đủ Phần I–IX, có ảnh kiểm thử 11 chức năng
- [ ] `Nhom_7_Slides.pptx`
- [ ] Biên bản họp 3 lần
- [ ] Đổi hết tên tệp mẫu `Nhom_X_…` thành `Nhom_7_…`
- [ ] Mỗi thành viên giải thích được class mình phụ trách

## Nhật ký cập nhật

| Ngày | Người | Nội dung |
|---|---|---|
| 18/11 | Khôi | Tạo bảng tiến độ |
| 18/11 | Khôi | Gộp PR #1 vào `main`: 3.6, 3.7, 3.8, CN 3/5/10/0, Test 10, Test 12 (file) xong |
| 25/11 | Khôi | Hỗ trợ Hanh (Hanh bận, đã xin phép): sửa CN 2–4 (`searchID` không phân biệt hoa/thường, thông báo tiếng Anh, comment đầu hàm); Test 02–04 9/9 đạt; review code Phong thay Hanh (`BankAccount.cpp/.h`, `sortAccounts`: Đạt) |
| 25/11 | Khôi | Chạy lại Test 10, Test 12 (file) và Exit trên `main` `1ece4c0`: 10/10 đạt, đưa bảng lên `tests/TEST-CASE-CN10-CN12.md` |
| 26/11 | Phong | Viết test case CN 6 (Test 06): `tests/TEST-CASE-CN6.md`, 8 test, chưa chạy |
| 27/11 | Khánh | Bổ sung trạng thái review: 3.1 chờ Trung duyệt (PR #3 đã gộp, chưa có review); 3.2 chờ Khánh duyệt sau khi Khôi sửa (PR #7); 4.3 chưa có gì để duyệt |
| 27/11 | Khánh | Chạy Test 01, Test 05 trên `main` `49150ad` (g++ của Dev-C++): 5/5 đạt, điền kết quả vào `tests/TEST-CASE-CN1-CN5.md` |
| 27/11 | Khánh | Duyệt code CN 2–4 của Hanh (`searchID`, `findByID`, `getUserChoice`, `addAccountType`, `updateAccountType`): Đạt, ghi kết quả vào comment đầu hàm |
| 27/11 | Khôi | Gộp PR #9 (Khánh) và PR #8 (Đạt, Test 07 và 11) vào `main` |
| 27/11 | Khôi | Sửa 5 lỗi nhập liệu và lưu file: `nan`/`inf`/`0x10` lọt qua ô nhập số và file, hết đầu vào thì lặp vô hạn, lưu hỏng giữa chừng thì file còn 0 byte, file có BOM mất bản ghi đầu. 13/13 test đạt: [tests/TEST-CASE-LOI-NHAP-LIEU.md](tests/TEST-CASE-LOI-NHAP-LIEU.md) |
| 29/11 | Phong | Chạy Test 06 (CN 6): 8/8 đạt, điền kết quả vào `tests/TEST-CASE-CN6.md`. Sửa 2 lỗi: `Utils.h` thêm `#include <stdexcept>` (thiếu thì g++ 4.9.2 báo lỗi `std::invalid_argument`, không build được); `BankAccount.cpp` luôn có dấu cách giữa các cột và nới cột Type/Owner (trước đó tên loại dài như `Basic Savings` in dính liền tên chủ tài khoản). Chạy lại 8/8 đạt |
| 29/11 | Khôi | Gộp PR #10 (sửa lỗi nhập liệu, giải xung đột với PR #13). Gộp PR #11 của Trung: Khôi gộp `main` vào nhánh, sửa 2 lỗi (Ctrl+Z ở menu làm chương trình dừng đột ngột, ở bước chọn AccountType lặp vô hạn), bỏ 2 file `~$*.docx`. Gộp PR #12 (ảnh Khánh). Gom ảnh về `tests/anh/`, 3 ảnh nháp của Hanh chuyển vào `tai-lieu/ban-nhap-hanh/`. Viết và chạy hộ Tài Test 08, 09: 8/8 đạt |
