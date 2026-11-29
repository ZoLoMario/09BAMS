/*
 * File: Nhom_7_Code.cpp
 * Mo ta: Topic 09 - Bank Account Management System (BankAccountPrj), Nhom 7, INT1339.
 *        File gop toan bo ma nguon (8 file .h va 7 file .cpp) de nop theo huong dan:
 *        thu tu: tien ich -> AccountType -> AccountTypeList -> BankAccount ->
 *        BankAccountList -> Menu -> BankAccountManager -> main().
 *        Ban tach file day du: thu muc ma nguon kem BankAccountPrj.dev.
 * Bien dich: g++ -std=c++11 Nhom_7_Code.cpp -o Nhom_7_Code
 * Du lieu: accounttypes.txt, bankaccounts.txt cung thu muc voi file chay.
 */

// ===================== Utils.h =====================
/*
 * File: Utils.h
 * Mo ta: Ham dung chung (trim, toLower, split) va cac ham nhap lieu an toan
 * Nguoi viet: K26DTCN028 - Ngo Dinh Tai
 * Ngay viet: 17/11/2026
 * Nguoi sua: K26DTCN115 - Luong Duc Trung, 28/11/2026 (viet lai cac ham nhap:
 *              kiem tra trang thai cin khi het dau vao, chan NaN/Inf, them header)
 *            K26DTCN100 - Vu Dang Khoi, 29/11/2026 (gop ban sua loi nhap lieu: het dau vao
 *              nem InputEnded de chuong trinh thoat gon; chan "0x10", "nan" dang chu)
 */


#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <exception>

namespace Utils {

    /*
     * Class: InputEnded
     * Chuc nang: Bao het dau vao (Ctrl+Z tren Windows, Ctrl+D tren Linux, hoac file
     *            nhap da het dong). Khong ke thua runtime_error de cac khoi
     *            catch(runtime_error) nhap lai khong bat nham roi hoi lai mai.
     * Nguoi viet: K26DTCN100 - Vu Dang Khoi, 27/11/2026
     */
    class InputEnded : public std::exception {
    public:
        const char* what() const noexcept override { return "Input ended (EOF)."; }
    };

    /*
     * Ham: isPlainNumber
     * Chuc nang: Chi nhan chu so, dau '+'/'-', dau '.', 'e'/'E' (so mu).
     *            std::stod con doc duoc "nan", "inf", "0x10" (=16) nen phai chan truoc.
     * Nguoi viet: K26DTCN100 - Vu Dang Khoi, 27/11/2026
     */
    inline bool isPlainNumber(const std::string& text) {
        bool hasDigit = false;
        for (std::size_t i = 0; i < text.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(text[i]);
            if (std::isdigit(c)) {
                hasDigit = true;
            } else if (c != '+' && c != '-' && c != '.' && c != 'e' && c != 'E') {
                return false;
            }
        }
        return hasDigit;
    }

    // Xóa khoảng trắng ở đầu và cuối chuỗi
    inline std::string trim(const std::string& str) {
        const std::string whitespace = " \t\r\n";

        std::size_t start = str.find_first_not_of(whitespace);
        if (start == std::string::npos) {
            return "";
        }

        std::size_t end = str.find_last_not_of(whitespace);
        return str.substr(start, end - start + 1);
    }

    // Chuyển chuỗi sang chữ thường
    inline std::string toLower(const std::string& str) {
        std::string result = str;

        std::transform(
            result.begin(),
            result.end(),
            result.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        return result;
    }

    // Tách chuỗi theo dấu phân cách
    inline std::vector<std::string> split(
        const std::string& s,
        char delimiter
    ) {
        std::vector<std::string> tokens;
        std::istringstream stream(s);
        std::string token;

        while (std::getline(stream, token, delimiter)) {
            tokens.push_back(trim(token));
        }

        return tokens;
    }

    // Kiểm tra trạng thái nhập liệu
    // 29/11 Khoi: nem InputEnded thay cho runtime_error. Truoc day runtime_error
    // bi chooseAccountType bat roi hoi lai mai (lap vo han), con o menu chinh thi
    // khong ai bat nen chuong trinh bi dung dot ngot (terminate)
    inline void checkInput() {
        if (std::cin.eof() || !std::cin) {
            throw InputEnded();
        }
    }

    // Nhập chuỗi không rỗng và không chứa dấu phẩy
    inline std::string inputNonEmptyString(
        const std::string& prompt
    ) {
        std::string value;

        while (true) {
            std::cout << prompt;

            if (!std::getline(std::cin, value)) {
                checkInput();
            }

            value = trim(value);

            if (value.empty()) {
                std::cout
                    << "[Error] Input cannot be empty. Please try again.\n";
            }
            else if (value.find(',') != std::string::npos) {
                std::cout
                    << "[Error] Input cannot contain commas (','). Please try again.\n";
            }
            else {
                return value;
            }
        }
    }

    // Nhập số thực
    // strictlyGreater = true  : val > minVal
    // strictlyGreater = false : val >= minVal
    inline double inputDouble(
        const std::string& prompt,
        double minVal,
        bool strictlyGreater
    ) {
        std::string line;

        while (true) {
            std::cout << prompt;

            if (!std::getline(std::cin, line)) {
                checkInput();
            }

            line = trim(line);

            try {
                // 29/11 Khoi: chan "0x10" (stod doc thanh 16), "nan", "inf"
                if (!isPlainNumber(line)) {
                    throw std::invalid_argument("Not a plain number");
                }

                size_t idx = 0;

                const double val = std::stod(line, &idx);

                if (idx != line.length() || !std::isfinite(val)) {
                    throw std::invalid_argument("Invalid number");
                }

                if (strictlyGreater && val <= minVal) {
                    std::cout
                        << "[Error] Value must be greater than "
                        << minVal << ". Please try again.\n";
                }
                else if (!strictlyGreater && val < minVal) {
                    std::cout
                        << "[Error] Value must be greater than or equal to "
                        << minVal << ". Please try again.\n";
                }
                else {
                    return val;
                }

            }
            catch (const std::exception&) {
                std::cout
                    << "[Error] Invalid number format. Please try again.\n";
            }
        }
    }

    // Nhập số nguyên trong khoảng [minVal, maxVal]
    inline int inputInt(
        const std::string& prompt,
        int minVal,
        int maxVal
    ) {
        std::string line;

        while (true) {
            std::cout << prompt;

            if (!std::getline(std::cin, line)) {
                checkInput();
            }

            line = trim(line);

            try {
                size_t idx = 0;

                const int val = std::stoi(line, &idx);

                if (idx != line.length()) {
                    throw std::invalid_argument("Invalid integer");
                }

                if (val < minVal || val > maxVal) {
                    std::cout
                        << "[Error] Please enter a number between "
                        << minVal << " and " << maxVal << ".\n";
                }
                else {
                    return val;
                }

            }
            catch (const std::exception&) {
                std::cout
                    << "[Error] Invalid integer. Please try again.\n";
            }
        }
    }

}

#endif

// ===================== DataFile.h =====================
/*
 * File: DataFile.h
 * Mo ta: Ham dung chung cho 2 ham loadFromFile: tach mot dong du lieu thanh cac
 *        truong, bao loi dong sai dinh dang. Chap nhan ca dau ',' (theo de bai)
 *        va dau '|' (dinh dang saveToFile hien tai) de nhom chua phai sua 2 file.
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 */
#ifndef DATA_FILE_H
#define DATA_FILE_H

#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace DataFile {

/*
 * Ham: trim
 * Chuc nang: Xoa khoang trang, tab, xuong dong o dau va cuoi chuoi
 * Tham so: text - chuoi can xu ly
 * Tra ve: chuoi da cat
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
inline std::string trim(const std::string& text) {
    const char* SPACES = " \t\r\n";
    const std::string::size_type first = text.find_first_not_of(SPACES);
    if (first == std::string::npos) {
        return "";
    }
    const std::string::size_type last = text.find_last_not_of(SPACES);
    return text.substr(first, last - first + 1);
}

/*
 * Ham: isSkippableLine
 * Chuc nang: Dong trong hoac dong chu thich (bat dau bang '#') thi bo qua
 * Tham so: line - mot dong doc tu file
 * Tra ve: true neu bo qua duoc
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
inline bool isSkippableLine(const std::string& line) {
    const std::string content = trim(line);
    return content.empty() || content[0] == '#';
}

/*
 * Ham: isHeaderLine
 * Chuc nang: Nhan dien dong tieu de khong co dau '#', vd "accountTypeID, typeName, ..."
 * Tham so: line - dong doc tu file; firstFieldName - ten cot dau tien
 * Tra ve: true neu dong bat dau bang ten cot dau tien
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
inline bool isHeaderLine(const std::string& line, const std::string& firstFieldName) {
    return trim(line).compare(0, firstFieldName.size(), firstFieldName) == 0;
}

/*
 * Ham: splitRecord
 * Chuc nang: Tach mot dong thanh dung expectedCount truong (da trim).
 *            Dong co dau '|' thi tach theo '|', nguoc lai tach theo ','.
 * Tham so: line - dong du lieu; expectedCount - so truong can co;
 *          fields - ket qua; error - ly do sai (neu co)
 * Tra ve: true neu dung so truong va khong truong nao rong
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
inline bool splitRecord(const std::string& line, std::size_t expectedCount,
                        std::vector<std::string>& fields, std::string& error) {
    const char delimiter = (line.find('|') != std::string::npos) ? '|' : ',';
    fields.clear();
    std::istringstream stream(line);
    std::string token;
    while (std::getline(stream, token, delimiter)) {
        fields.push_back(trim(token));
    }
    if (fields.size() != expectedCount) {
        std::ostringstream message;
        message << "expected " << expectedCount << " fields but found " << fields.size();
        error = message.str();
        return false;
    }
    for (std::size_t i = 0; i < fields.size(); i++) {
        if (fields[i].empty()) {
            std::ostringstream message;
            message << "field " << (i + 1) << " is empty";
            error = message.str();
            return false;
        }
    }
    return true;
}

/*
 * Ham: parseNumber
 * Chuc nang: Doi chuoi sang so thuc, khong chap nhan ky tu thua (vd "12abc")
 * Tham so: text - chuoi so; value - ket qua
 * Tra ve: true neu doi duoc
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
inline bool parseNumber(const std::string& text, double& value) {
    // Sua 27/11/2026 (Khoi): chi nhan chu so, '+', '-', '.', 'e', 'E' va so huu han;
    // truoc day "nan" (lai suat) va "0x10" (= 16) van nap duoc tu file
    bool hasDigit = false;
    for (std::size_t i = 0; i < text.size(); i++) {
        const unsigned char c = static_cast<unsigned char>(text[i]);
        if (std::isdigit(c)) {
            hasDigit = true;
        } else if (c != '+' && c != '-' && c != '.' && c != 'e' && c != 'E') {
            return false;
        }
    }
    if (!hasDigit) {
        return false;
    }
    try {
        std::size_t used = 0;
        value = std::stod(text, &used);
        return used == text.size() && std::isfinite(value);
    } catch (...) {
        return false;
    }
}

/*
 * Ham: removeBom
 * Chuc nang: Bo 3 byte BOM UTF-8 (EF BB BF) o dau dong. Notepad cu luu "UTF-8"
 *            kem BOM; neu khong bo thi ma dau tien thanh "\xEF\xBB\xBFT01", khong
 *            tim thay T01 va moi BankAccount thuoc T01 bi bo qua.
 * Tham so: line - dong dau tien doc tu file (sua tai cho)
 * Tra ve: khong
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 27/11/2026
 * Nguoi duyet:
 * Ngay duyet:
 * Ket qua:
 */
inline void removeBom(std::string& line) {
    if (line.size() >= 3 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        line.erase(0, 3);
    }
}

/*
 * Ham: canWrite
 * Chuc nang: Kiem tra ghi duoc vao file ma KHONG xoa noi dung cu (mo che do noi
 *            duoi). File chi doc (Read-only) thi tra ve false.
 * Tham so: filename - ten file
 * Tra ve: true neu ghi duoc
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 27/11/2026
 * Nguoi duyet:
 * Ngay duyet:
 * Ket qua:
 */
inline bool canWrite(const std::string& filename) {
    std::ofstream probe(filename.c_str(), std::ios::app);
    return probe.is_open();
}

/*
 * Ham: replaceFile
 * Chuc nang: Thay file that bang file tam da ghi xong. Ghi ra file tam truoc roi
 *            moi thay, de ghi hong giua chung (o dia day, mat dien) khong lam file
 *            that bi xoa trang. Windows khong cho rename de len file da co nen
 *            phai xoa file cu truoc.
 * Tham so: tempName - file tam (vd accounttypes.txt.tmp); filename - file that
 * Tra ve: true neu thay thanh cong; that bai thi xoa file tam, file that giu nguyen
 *         (tru truong hop hiem: xoa xong ma rename loi, khi do du lieu con o file tam)
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 27/11/2026
 * Nguoi duyet:
 * Ngay duyet:
 * Ket qua:
 */
inline bool replaceFile(const std::string& tempName, const std::string& filename) {
    std::remove(filename.c_str());
    if (std::rename(tempName.c_str(), filename.c_str()) != 0) {
        return false;
    }
    return true;
}

} // namespace DataFile

#endif

// ===================== AccountType.h =====================
/*
 * File: AccountType.h
 * Mo ta: Khai bao lop AccountType - mot loai tai khoan ngan hang
 *        (ma loai, ten loai, tien te, lai suat)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi sua: K26DTCN019 - Nguyen Quoc Khanh, 20/11/2026 (them screenString cho CN 1)
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 */
#ifndef ACCOUNTTYPE_H
#define ACCOUNTTYPE_H

#include <string>

class AccountType {
private:
    std::string accountTypeID;  // ma loai: khong rong, khong trung
    std::string typeName;       // ten loai: khong rong
    std::string currency;       // tien te: khong rong
    double interestRate;        // lai suat (ty le, vd 0.045 = 4,5%/nam): > 0

public:
    AccountType(std::string id, std::string name,
                std::string curr, double rate);

    // Getters
    const std::string& getAccountTypeID() const;
    const std::string& getTypeName() const;
    const std::string& getCurrency() const;
    double getInterestRate() const;

    // Setters
    void setTypeName(const std::string& value);
    void setCurrency(const std::string& value);
    void setInterestRate(double value);

    // Chuoi ghi tep: "accountTypeID, typeName, currency, interestRate"
    std::string toString() const;
    // Chuoi hien thi mot dong trong bang (CN 1)
    std::string screenString() const;
    // So sanh theo typeName, trung thi theo accountTypeID
    int compareTo(const AccountType& other) const;
};

#endif

// ===================== AccountTypeList.h =====================
/*
 * File: AccountTypeList.h
 * Mo ta: Quan ly danh sach AccountTypeList (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 */
#include <string>
#include <vector>

class AccountTypeList {
private:
    std::vector<AccountType> accountTypes;

public:
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    int searchID(const std::string& id) const;
    AccountType* findByID(const std::string& id);
    const AccountType* findByID(const std::string& id) const;
    AccountType getUserChoice() const;
    void addAccountType(const AccountType& type);
    bool updateAccountType(const std::string& id, const AccountType& updated);
    void listAccountTypes() const;
    const std::vector<AccountType>& getAll() const;
};

// ===================== BankAccount.h =====================
/*
 * File: BankAccount.h
 * Mo ta: Khai bao class BankAccount - mot tai khoan ngan hang, lien ket toi mot AccountType.
 *        Sap xep theo typeName, trung thi theo accountID (operator<).
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong (khung .h: K26DTCN089 - Vu Trong Hanh)
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 */
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H
#include <string>

class BankAccount {
private:
    std::string accountID;
    AccountType accountType;
    std::string ownerName;
    std::string accountNumber;
    double balance{0.0};

public:
    BankAccount() = default;
    BankAccount(const std::string& id, const AccountType& type, const std::string& owner,
                const std::string& number, double amount);

    const std::string& getAccountID() const;
    const AccountType& getAccountType() const;
    const std::string& getOwnerName() const;
    const std::string& getAccountNumber() const;
    double getBalance() const;

    void setAccountType(const AccountType& value);
    void setOwnerName(const std::string& value);
    void setAccountNumber(const std::string& value);
    void setBalance(double value);

    std::string toString() const;
    std::string screenString() const;
    static std::string screenHeader();
    int compareTo(const BankAccount& other) const;
    bool operator<(const BankAccount& other) const;
    bool operator==(const BankAccount& other) const;
};

#endif

// ===================== BankAccountList.h =====================
/*
 * File: BankAccountList.h
 * Mo ta: Quan ly danh sach BankAccountList (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 17/11/2026
 */
#include <string>
#include <vector>

class BankAccountList {
private:
    std::vector<BankAccount> bankAccounts;
    const AccountTypeList& accountTypeList;
    void sortAccounts();

public:
    explicit BankAccountList(const AccountTypeList& types);
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    int searchID(const std::string& id) const;
    void addBankAccount(const BankAccount& account);
    bool removeBankAccount(const std::string& id);
    bool updateBankAccount(const std::string& id, const BankAccount& updated);
    const BankAccount* findByID(const std::string& id) const;
    bool deposit(const std::string& id, double amount);
    bool withdraw(const std::string& id, double amount);
    const std::vector<BankAccount>& getAll() const;
    void syncAccountType(const std::string& oldTypeID, const AccountType& updated);
    void listBankAccounts() const;
    void printBasedAccountTypeName(const std::string& typeName) const;
};

// ===================== Menu.h =====================
/*
 * File: Menu.h
 * Mo ta: Quan ly danh sach Menu (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN115 - Luong Duc Trung
 * Ngay viet: 16/11/2026
 */

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

class Menu {
public:
    // Hiển thị danh sách menu và trả về lựa chọn từ 1 đến N
    static int getChoice(const std::vector<std::string>& options);
};

#endif

// ===================== BankAccountManager.h =====================
/*
 * File: BankAccountManager.h
 * Mo ta: Lop dieu phoi chuong trinh (BankAccountManager trong UML): nap 2 file
 *        du lieu, hien menu 11 chuc nang + mo rong + Exit, goi AccountTypeList
 *        va BankAccountList. Exit khong tu ghi de file.
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:
 */
#ifndef BANK_ACCOUNT_MANAGER_H
#define BANK_ACCOUNT_MANAGER_H
#include <string>

class BankAccountManager {
private:
    // accountTypeList phai khai bao TRUOC bankAccountList vi bankAccountList giu tham chieu toi no
    AccountTypeList accountTypeList;
    BankAccountList bankAccountList;
    bool hasUnsavedTypes;
    bool hasUnsavedAccounts;

    void loadData();
    void showMenu() const;
    bool handleChoice(int choice);
    std::string inputField(const std::string& prompt) const;
    AccountType chooseAccountType() const;

    void listAccountTypes() const;      // CN 1
    void addAccountType();              // CN 2
    void searchAccountType() const;     // CN 3
    void updateAccountType();           // CN 4
    void saveAccountTypes();            // CN 5
    void listBankAccounts() const;      // CN 6
    void searchBankAccounts() const;    // CN 7
    void addBankAccount();              // CN 8
    void removeBankAccount();           // CN 9
    void updateBankAccount();           // CN 10
    void saveBankAccounts();            // CN 11
    void depositMoney();                // mo rong 12
    void withdrawMoney();               // mo rong 13
    void showYearlyInterest() const;    // mo rong 14
    bool confirmExit() const;           // 0

public:
    BankAccountManager();
    int run();
};

#endif

// ===================== AccountType.cpp =====================
/*
 * File: AccountType.cpp
 * Mo ta: Cai dat lop AccountType - mot loai tai khoan ngan hang
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi sua: K26DTCN019 - Nguyen Quoc Khanh, 20/11/2026
 *            (sua toString giu du chu so lai suat, them screenString)
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 *
 * Ghi chu chung cho constructor, getter, setter:
 *   Nguoi viet: K26DTCN089 - Vu Trong Hanh | Ngay viet: 16/11/2026
 */

//Khai bao thu vien
#include <sstream>
#include <iomanip>
#include <utility>
using namespace std;

//Ham khoi tao co tham so
AccountType::AccountType(string id, string name, string curr, double rate)
    : accountTypeID(move(id)), typeName(move(name)),
      currency(move(curr)), interestRate(rate) {}

//Cac ham getter
const string& AccountType::getAccountTypeID() const { return accountTypeID; }
const string& AccountType::getTypeName() const { return typeName; }
const string& AccountType::getCurrency() const { return currency; }
double AccountType::getInterestRate() const { return interestRate; }

//Cac ham setter
void AccountType::setTypeName(const string& value) { typeName = value; }
void AccountType::setCurrency(const string& value) { currency = value; }
void AccountType::setInterestRate(double value) { interestRate = value; }

/*
 * Ham: toString
 * Chuc nang: Tao chuoi ghi tep theo dinh dang cua de bai, cac truong cach nhau
 *            bang dau phay. Lai suat ghi day du chu so (0.045 giu nguyen 0.045,
 *            khong lam tron thanh 0.05 nhu ban cu dung setprecision(2)).
 * Tham so: khong
 * Tra ve: chuoi "accountTypeID, typeName, currency, interestRate"
 * Nguoi viet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay viet: 20/11/2026
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 * Ket qua:
 */
string AccountType::toString() const {
    ostringstream out;
    //Do chinh xac mac dinh (6 chu so co nghia) du cho lai suat 3-4 chu so thap phan
    out << accountTypeID << ", " << typeName << ", " << currency
        << ", " << interestRate;
    return out.str();
}

/*
 * Ham: screenString
 * Chuc nang: Tao mot dong cua bang hien thi CN 1, can cot bang setw.
 *            Lai suat in 4 chu so thap phan va them cot phan tram cho de doc.
 * Tham so: khong
 * Tra ve: chuoi dang "| T01      | Savings         | VND      |   0.0450 |   4.50% |"
 * Nguoi viet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay viet: 20/11/2026
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 * Ket qua:
 */
string AccountType::screenString() const {
    ostringstream out;
    out << "| " << left << setw(9) << accountTypeID
        << "| " << setw(16) << typeName
        << "| " << setw(9) << currency
        << "| " << right << fixed << setprecision(4) << setw(12) << interestRate
        << " | " << setprecision(2) << setw(7) << interestRate * 100 << "% |";
    return out.str();
}

//So sanh theo typeName, trung thi theo accountTypeID
int AccountType::compareTo(const AccountType& other) const {
    if (typeName < other.typeName) return -1;
    if (typeName > other.typeName) return 1;
    return accountTypeID.compare(other.accountTypeID);
}

// ===================== AccountTypeList.cpp =====================
/*
 * File: AccountTypeList.cpp
 * Mo ta: Quan ly danh sach AccountTypeList (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 */
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
/*
 * Ham: loadFromFile
 * Chuc nang: Doc danh sach AccountType tu file. Dong sai dinh dang, truong rong,
 *            lai suat khong phai so hoac <= 0, ma trung: bo qua va bao ro so dong.
 * Tham so: filename - ten file (accounttypes.txt)
 * Tra ve: false neu khong mo duoc file (file thieu), nguoc lai true
 * Nguoi viet: K26DTCN019 - Nguyen Quoc Khanh
 * Kiem tra loi nap file: K26DTCN100 - Vu Dang Khoi, 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
bool AccountTypeList::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }
    accountTypes.clear();
    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line)) {
        lineNumber++;
        if (lineNumber == 1) {
            DataFile::removeBom(line);  // 27/11 Khoi: file Notepad luu kem BOM
        }
        if (DataFile::isSkippableLine(line) || DataFile::isHeaderLine(line, "accountTypeID")) {
            continue;
        }
        std::vector<std::string> fields;
        std::string error;
        double rate = 0.0;
        if (!DataFile::splitRecord(line, 4, fields, error)) {
            // error da duoc splitRecord ghi
        } else if (!DataFile::parseNumber(fields[3], rate)) {
            error = "interestRate is not a number";
        } else if (rate <= 0) {
            error = "interestRate must be greater than 0";
        } else if (searchID(fields[0]) >= 0) {
            error = "duplicate accountTypeID " + fields[0];
        } else {
            accountTypes.emplace_back(fields[0], fields[1], fields[2], rate);
            continue;
        }
        std::cerr << "Warning: " << filename << " line " << lineNumber
                  << " skipped (" << error << "): " << line << '\n';
    }
    return true;
}

/*
 * Ham: saveToFile (CN 5)
 * Chuc nang: Ghi toan bo danh sach AccountType ra file theo dinh dang cua de bai
 *            (dau ','), dong dau la dong chu thich ten cot (loadFromFile bo qua
 *            dong bat dau bang '#'). Dung ofstream (RAII) nen file tu dong dong.
 * Tham so: filename - ten file (accounttypes.txt)
 * Tra ve: false neu khong mo duoc file hoac ghi loi, nguoc lai true
 * Nguoi viet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay viet: 20/11/2026
 * Nguoi sua: K26DTCN100 - Vu Dang Khoi, 27/11/2026 (ghi ra file tam roi moi thay
 *   file that; truoc day ghi hong giua chung thi accounttypes.txt con 0 byte)
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 * Ket qua:
 */
bool AccountTypeList::saveToFile(const std::string& filename) const {
    if (!DataFile::canWrite(filename)) return false;  // file chi doc: giu nguyen
    const std::string tempName = filename + ".tmp";
    {
        std::ofstream out(tempName);
        if (!out.is_open()) return false;
        out << "# accountTypeID, typeName, currency, interestRate\n";
        for (const auto& t : accountTypes)
            out << t.toString() << '\n';
        out.flush();
        //Kiem tra trang thai luong sau khi ghi (vd o dia day)
        if (!out) {
            out.close();
            std::remove(tempName.c_str());
            return false;
        }
    }
    return DataFile::replaceFile(tempName, filename);
}

/*
 * Ham: searchID (CN 3)
 * Chuc nang: Tim vi tri AccountType theo ma, KHONG phan biet hoa/thuong
 *            (nhap "t01" van tim ra "T01")
 * Tham so: id - ma can tim
 * Tra ve: vi tri trong danh sach; -1 neu khong co
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi duyet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay duyet: 27/11/2026
 * Ket qua: Dat
 */
int AccountTypeList::searchID(const std::string& id) const {
    const std::string key = Utils::toLower(Utils::trim(id));
    for (std::size_t i = 0; i < accountTypes.size(); ++i) {
        if (Utils::toLower(accountTypes[i].getAccountTypeID()) == key) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

/*
 * Ham: findByID (CN 3, CN 4)
 * Chuc nang: Tra con tro toi AccountType co ma id (dung searchID)
 * Tham so: id - ma can tim
 * Tra ve: con tro; nullptr neu khong co
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi duyet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay duyet: 27/11/2026
 * Ket qua: Dat
 */
AccountType* AccountTypeList::findByID(const std::string& id) {
    const int i = searchID(id);
    return i < 0 ? nullptr : &accountTypes[static_cast<std::size_t>(i)];
}
const AccountType* AccountTypeList::findByID(const std::string& id) const {
    const int i = searchID(id);
    return i < 0 ? nullptr : &accountTypes[static_cast<std::size_t>(i)];
}

/*
 * Ham: getUserChoice (dung cho CN 8, CN 10)
 * Chuc nang: Hien bang AccountType, cho nguoi dung nhap ma loai de chon
 * Tham so: khong
 * Tra ve: AccountType da chon; nem std::runtime_error neu danh sach rong
 *         hoac ma khong ton tai (BankAccountManager bat loi va cho chon lai)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi duyet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay duyet: 27/11/2026
 * Ket qua: Dat. Gop y: neu het dau vao (Ctrl+Z / EOF) thi id rong, ham nem loi
 *   'not found' va chooseAccountType hoi lai mai (lap vo han); nen kiem tra
 *   std::cin sau getline va nem loi rieng khi het dau vao.
 */
AccountType AccountTypeList::getUserChoice() const {
    if (accountTypes.empty()) {
        throw std::runtime_error("AccountType list is empty.");
    }
    listAccountTypes();
    std::string id;
    std::cout << "Enter accountTypeID: ";
    // 27/11 Khoi: het dau vao thi nem InputEnded (theo gop y cua Khanh khi duyet code),
    // truoc day id rong -> "not found" -> chooseAccountType hoi lai mai
    if (!std::getline(std::cin >> std::ws, id)) {
        throw Utils::InputEnded();
    }
    const AccountType* found = findByID(id);
    if (!found) {
        throw std::runtime_error("AccountType ID not found.");
    }
    return *found;
}

/*
 * Ham: addAccountType (CN 2)
 * Chuc nang: Them AccountType moi vao cuoi danh sach; ma trung (khong phan
 *            biet hoa/thuong) thi nem loi
 * Tham so: type - AccountType da nhap va kiem tra o BankAccountManager
 * Tra ve: khong; nem std::invalid_argument neu ma da ton tai
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi duyet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay duyet: 27/11/2026
 * Ket qua: Dat
 */
void AccountTypeList::addAccountType(const AccountType& type) {
    if (searchID(type.getAccountTypeID()) >= 0) {
        throw std::invalid_argument("AccountType ID already exists.");
    }
    accountTypes.push_back(type);
}

/*
 * Ham: updateAccountType (CN 4)
 * Chuc nang: Sua AccountType co ma id; ma moi khong duoc trung ma cua loai KHAC
 * Tham so: id - ma loai can sua; updated - du lieu moi
 * Tra ve: true neu sua duoc; false neu khong co ma id hoac ma moi bi trung
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi duyet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay duyet: 27/11/2026
 * Ket qua: Dat
 */
bool AccountTypeList::updateAccountType(const std::string& id, const AccountType& updated) {
    AccountType* current = findByID(id);
    if (!current) {
        return false;
    }
    const int other = searchID(updated.getAccountTypeID());
    if (other >= 0 && &accountTypes[static_cast<std::size_t>(other)] != current) {
        return false;
    }
    *current = updated;
    return true;
}

/*
 * Ham: listAccountTypes (CN 1)
 * Chuc nang: Hien thi toan bo danh muc AccountType dang bang (tieu de, tung dong,
 *            tong so). Danh sach rong thi bao "Danh sach AccountType trong!".
 *            Ham nay cung duoc getUserChoice dung khi chon loai tai khoan.
 * Tham so: khong
 * Tra ve: khong
 * Nguoi viet: K26DTCN019 - Nguyen Quoc Khanh
 * Ngay viet: 20/11/2026
 * Nguoi duyet: K26DTCN115 - Luong Duc Trung
 * Ngay duyet:
 * Ket qua:
 */
void AccountTypeList::listAccountTypes() const {
    if (accountTypes.empty()) {
        std::cout << "Danh sach AccountType trong!\n";
        return;
    }
    const std::string border =
        "+----------+-----------------+----------+--------------+----------+";
    std::cout << border << '\n'
              << "| TypeID   | TypeName        | Currency | InterestRate |  Rate(%) |\n"
              << border << '\n';
    for (const auto& t : accountTypes)
        std::cout << t.screenString() << '\n';
    std::cout << border << '\n'
              << "Tong so: " << accountTypes.size() << " AccountType.\n";
}

const std::vector<AccountType>& AccountTypeList::getAll() const { return accountTypes; }

// ===================== BankAccount.cpp =====================
/*
 * File: BankAccount.cpp
 * Mo ta: Quan ly danh sach BankAccount (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat. Gop y: dong "Mo ta" o tren nen la "Cai dat lop BankAccount - mot
 *   tai khoan"; screenString/screenHeader chua duoc listBankAccounts (CN 6) goi.
 */
#include <iomanip>
#include <sstream>

// Do rong cac cot khi in ra man hinh bang screenString() (tinh ca 1 dau cach ngan cot).
// Gia tri dai hon cot van in du, chi lam lech cot, khong dinh vao cot sau (xem printColumn)
const int ID_WIDTH = 8;
const int TYPE_WIDTH = 16;
const int OWNER_WIDTH = 24;
const int NUMBER_WIDTH = 12;
const int BALANCE_WIDTH = 18;

namespace {
// In mot cot can trai rong width ky tu, LUON ket thuc bang 1 dau cach:
// std::setw khong cat chuoi, nen neu khong co dau cach nay thi gia tri dai
// (vd typeName "Basic Savings") se dinh lien vao cot tiep theo
void printColumn(std::ostream& out, const std::string& value, int width) {
    out << std::left << std::setw(width - 1) << value << ' ';
}
}

/*
 * Ham: BankAccount (constructor)
 * Chuc nang: Tao tai khoan voi day du thong tin
 * Tham so: id - accountID; type - AccountType cua tai khoan; owner - ownerName;
 *          number - accountNumber; amount - balance ban dau
 * Tra ve: khong
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
BankAccount::BankAccount(const std::string& id, const AccountType& type,
                         const std::string& owner, const std::string& number, double amount)
    : accountID(id), accountType(type), ownerName(owner),
      accountNumber(number), balance(amount) {}

/*
 * Ham: getAccountID, getAccountType, getOwnerName, getAccountNumber, getBalance
 * Chuc nang: Tra ve gia tri thuoc tinh tuong ung (chi doc)
 * Tham so: khong
 * Tra ve: gia tri thuoc tinh
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
const std::string& BankAccount::getAccountID() const { return accountID; }
const AccountType& BankAccount::getAccountType() const { return accountType; }
const std::string& BankAccount::getOwnerName() const { return ownerName; }
const std::string& BankAccount::getAccountNumber() const { return accountNumber; }
double BankAccount::getBalance() const { return balance; }

/*
 * Ham: setAccountType, setOwnerName, setAccountNumber, setBalance
 * Chuc nang: Gan gia tri moi cho thuoc tinh tuong ung
 *            (kiem tra rang buoc do BankAccountList/BankAccountManager thuc hien)
 * Tham so: value - gia tri moi
 * Tra ve: khong
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
void BankAccount::setAccountType(const AccountType& value) { accountType = value; }
void BankAccount::setOwnerName(const std::string& value) { ownerName = value; }
void BankAccount::setAccountNumber(const std::string& value) { accountNumber = value; }
void BankAccount::setBalance(double value) { balance = value; }

/*
 * Ham: toString
 * Chuc nang: Tao dong du lieu de GHI TEP bankaccounts.txt, dung dinh dang de bai:
 *            accountID, accountTypeID, ownerName, accountNumber, balance
 *            (ghi MA loai, khong ghi typeName, de loadFromFile tim lai duoc AccountType).
 *            Hien thi ra man hinh thi dung screenString().
 * Tham so: khong
 * Tra ve: chuoi mot dong, balance dang so thuong (std::fixed) 2 chu so thap phan,
 *         khong bao gio ra dang 1.2e+07
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026; 26/11/2026 doi sang dinh dang ghi tep
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
std::string BankAccount::toString() const {
    std::ostringstream out;
    out << accountID << ", " << accountType.getAccountTypeID() << ", " << ownerName
        << ", " << accountNumber << ", " << std::fixed << std::setprecision(2) << balance;
    return out.str();
}

/*
 * Ham: screenString
 * Chuc nang: Tra ve mot dong de in danh sach ra man hinh, cac cot can deu;
 *            balance can phai, 2 chu so thap phan, kem don vi tien te cua AccountType.
 *            Cac cot luon cach nhau it nhat 1 dau cach (gia tri dai chi lam lech cot)
 * Tham so: khong
 * Tra ve: chuoi da can cot
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 23/11/2026; 29/11/2026 sua loi typeName dai (vd "Basic Savings")
 *            in dinh lien vao ownerName: luon co dau cach giua cac cot, noi rong cot
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
std::string BankAccount::screenString() const {
    std::ostringstream out;
    printColumn(out, accountID, ID_WIDTH);
    printColumn(out, accountType.getTypeName(), TYPE_WIDTH);
    printColumn(out, ownerName, OWNER_WIDTH);
    printColumn(out, accountNumber, NUMBER_WIDTH);
    out << std::right << std::setw(BALANCE_WIDTH) << std::fixed << std::setprecision(2)
        << balance << ' ' << accountType.getCurrency();
    return out.str();
}

/*
 * Ham: screenHeader
 * Chuc nang: Tra ve dong tieu de cot + dong gach ngang cho bang screenString(),
 *            dung chung hang do rong cot nen tieu de luon thang hang voi du lieu
 * Tham so: khong
 * Tra ve: chuoi 2 dong (tieu de, gach ngang), khong co '\n' cuoi
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 23/11/2026; 29/11/2026 dung printColumn giong screenString
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
std::string BankAccount::screenHeader() {
    std::ostringstream out;
    printColumn(out, "ID", ID_WIDTH);
    printColumn(out, "Type", TYPE_WIDTH);
    printColumn(out, "Owner", OWNER_WIDTH);
    printColumn(out, "Number", NUMBER_WIDTH);
    out << std::right << std::setw(BALANCE_WIDTH) << "Balance" << " Currency" << '\n'
        << std::string(ID_WIDTH + TYPE_WIDTH + OWNER_WIDTH + NUMBER_WIDTH + BALANCE_WIDTH + 9, '-');
    return out.str();
}

/*
 * Ham: compareTo
 * Chuc nang: So sanh 2 tai khoan theo typeName, neu trung thi so sanh accountID.
 *            Khong phan biet hoa/thuong ("savings" va "Savings" xep cung nhom).
 * Tham so: other - tai khoan can so sanh
 * Tra ve: < 0 neu dung truoc other, 0 neu bang, > 0 neu dung sau
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026; 23/11/2026 doi sang khong phan biet hoa/thuong
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
int BankAccount::compareTo(const BankAccount& other) const {
    const std::string typeName = Utils::toLower(accountType.getTypeName());
    const std::string otherTypeName = Utils::toLower(other.accountType.getTypeName());
    const int typeCompare = typeName.compare(otherTypeName);
    if (typeCompare != 0) {
        return typeCompare;
    }
    return Utils::toLower(accountID).compare(Utils::toLower(other.accountID));
}

/*
 * Ham: operator<
 * Chuc nang: Thu tu sap xep cho std::sort: typeName tang dan, trung thi accountID tang dan
 * Tham so: other - tai khoan can so sanh
 * Tra ve: true neu tai khoan nay dung truoc other
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 23/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
bool BankAccount::operator<(const BankAccount& other) const {
    return compareTo(other) < 0;
}

/*
 * Ham: operator==
 * Chuc nang: Hai tai khoan bang nhau khi trung accountID (khong phan biet hoa/thuong)
 * Tham so: other - tai khoan can so sanh
 * Tra ve: true neu cung accountID
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 17/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
bool BankAccount::operator==(const BankAccount& other) const {
    return Utils::toLower(accountID) == Utils::toLower(other.accountID);
}

// ===================== BankAccountList.cpp =====================
/*
 * File: BankAccountList.cpp
 * Mo ta: Quan ly danh sach BankAccountList (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 17/11/2026
 */
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
BankAccountList::BankAccountList(const AccountTypeList& types) : accountTypeList(types) {}

/*
 * Ham: sortAccounts
 * Chuc nang: Sap xep danh sach theo typeName, trung thi theo accountID
 *            (dung BankAccount::operator< + std::sort)
 * Tham so: khong
 * Tra ve: khong
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 23/11/2026
 * Nguoi duyet: K26DTCN089 - Vu Trong Hanh
 * Ngay duyet: 25/11/2026
 * Ket qua: Dat
 */
void BankAccountList::sortAccounts() {
    std::sort(bankAccounts.begin(), bankAccounts.end());
}

/*
 * Ham: loadFromFile
 * Chuc nang: Doc danh sach BankAccount tu file (phai nap accounttypes.txt truoc).
 *            Dong sai dinh dang, truong rong, so du khong phai so hoac am,
 *            ma trung, accountType khong ton tai: bo qua va bao ro so dong.
 * Tham so: filename - ten file (bankaccounts.txt)
 * Tra ve: false neu khong mo duoc file (file thieu), nguoc lai true
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Kiem tra loi nap file: K26DTCN100 - Vu Dang Khoi, 18/11/2026
 *   (thay trimAccount cu: chuoi " \\t\\r\\n" cat nham chu t/r/n cuoi ten)
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
bool BankAccountList::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }
    bankAccounts.clear();
    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line)) {
        lineNumber++;
        if (lineNumber == 1) {
            DataFile::removeBom(line);  // 27/11 Khoi: file Notepad luu kem BOM
        }
        if (DataFile::isSkippableLine(line) || DataFile::isHeaderLine(line, "accountID")) {
            continue;
        }
        std::vector<std::string> fields;
        std::string error;
        double balance = 0.0;
        const AccountType* type = nullptr;
        if (!DataFile::splitRecord(line, 5, fields, error)) {
            // error da duoc splitRecord ghi
        } else if ((type = accountTypeList.findByID(fields[1])) == nullptr) {
            error = "accountType " + fields[1] + " does not exist";
        } else if (!DataFile::parseNumber(fields[4], balance) || !std::isfinite(balance)) {
            // std::stod doc duoc "nan"/"inf"; nan < 0 la false nen phai chan rieng
            error = "balance is not a number";
        } else if (balance < 0) {
            error = "balance must not be negative";
        } else if (searchID(fields[0]) >= 0) {
            error = "duplicate accountID " + fields[0];
        } else {
            bankAccounts.emplace_back(fields[0], *type, fields[2], fields[3], balance);
            continue;
        }
        std::cerr << "Warning: " << filename << " line " << lineNumber
                  << " skipped (" << error << "): " << line << '\n';
    }
    sortAccounts();
    return true;
}

/*
 * Ham: saveToFile (CN 11)
 * Chuc nang: Ghi danh sach BankAccount ra file: dong tieu de '#', moi dong la
 *            BankAccount::toString() (cac truong cach nhau ", ", cung dinh dang de bai).
 *            So du ghi dang thuong 2 chu so thap phan, khong ghi dang 1.2e+07.
 * Tham so: filename - ten file (bankaccounts.txt)
 * Tra ve: false neu khong mo duoc file hoac ghi loi, nguoc lai true
 * Nguoi viet: K26DTCN008 - Nguyen Thanh Dat
 * Ngay viet: 22/11/2026
 * Nguoi sua: K26DTCN107 - Nguyen Thanh Phong, 26/11/2026 (ghi tung dong bang toString())
 *            K26DTCN100 - Vu Dang Khoi, 27/11/2026 (ghi ra file tam roi moi thay file
 *            that; truoc day ghi hong giua chung thi bankaccounts.txt con 0 byte)
 * Nguoi duyet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay duyet:
 * Ket qua:
 */
bool BankAccountList::saveToFile(const std::string& filename) const {
    if (!DataFile::canWrite(filename)) return false;  // file chi doc: giu nguyen
    const std::string tempName = filename + ".tmp";
    {
        std::ofstream out(tempName);
        if (!out) return false;
        out << "# accountID, accountType, ownerName, accountNumber, balance\n";
        // Luu y: truong co dau ',' (chi co the den tu file '|' sua tay) se loi khi nap lai
        for (const auto& a : bankAccounts)
            out << a.toString() << '\n';
        out.flush();
        if (!out) {
            out.close();
            std::remove(tempName.c_str());
            return false;
        }
    }
    return DataFile::replaceFile(tempName, filename);
}

/*
 * Ham: searchID
 * Chuc nang: Tim vi tri BankAccount theo ma, KHONG phan biet hoa/thuong
 *            (nhap "a01" van tim ra "A01"; khi nap file "a01" bi bao trung voi "A01").
 *            Dung operator== cua std::string tren chuoi da chuan hoa (muc 6 de bai),
 *            giong AccountTypeList::searchID va BankAccount::operator==.
 * Tham so: id - ma can tim
 * Tra ve: vi tri trong danh sach; -1 neu khong co
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 17/11/2026
 * Nguoi sua: K26DTCN107 - Nguyen Thanh Phong, 26/11/2026 (khong phan biet hoa/thuong)
 * Nguoi duyet:
 * Ngay duyet:
 * Ket qua:
 */
int BankAccountList::searchID(const std::string& id) const {
    const std::string key = Utils::toLower(Utils::trim(id));
    for (std::size_t i = 0; i < bankAccounts.size(); ++i) {
        if (Utils::toLower(bankAccounts[i].getAccountID()) == key) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void BankAccountList::addBankAccount(const BankAccount& account) {
    if (searchID(account.getAccountID()) >= 0)
        throw std::invalid_argument("BankAccount ID da ton tai.");
    if (!accountTypeList.findByID(account.getAccountType().getAccountTypeID()))
        throw std::invalid_argument("AccountType khong ton tai.");
    bankAccounts.push_back(account);
    sortAccounts();
}

bool BankAccountList::removeBankAccount(const std::string& id) {
    const int i = searchID(id);
    if (i < 0) return false;
    bankAccounts.erase(bankAccounts.begin() + i);
    return true;
}

/*
 * Ham: updateBankAccount (CN 10)
 * Chuc nang: Cap nhat BankAccount theo ma, kiem tra rang buoc truoc khi ghi:
 *            ma moi khong trung ban ghi khac, accountType phai ton tai,
 *            ownerName/accountNumber khong rong, balance khong am.
 *            Ma moi chi khac ma cu ve hoa/thuong thi giu nguyen ma dang luu.
 * Tham so: id - ma tai khoan can sua; updated - du lieu moi
 * Tra ve: false neu khong tim thay id; nem std::invalid_argument neu vi pham rang buoc
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
bool BankAccountList::updateBankAccount(const std::string& id, const BankAccount& updated) {
    const int index = searchID(id);
    if (index < 0) {
        return false;
    }
    if (updated.getAccountID().empty() || updated.getOwnerName().empty()
        || updated.getAccountNumber().empty()) {
        throw std::invalid_argument("accountID, ownerName and accountNumber must not be empty.");
    }
    if (updated.getBalance() < 0) {
        throw std::invalid_argument("balance must not be negative.");
    }
    // So sanh theo index, khong so sanh chuoi: searchID khong phan biet hoa/thuong nen
    // "A01" != "a01" nhung van la chinh ban ghi dang sua, khong phai trung ma
    const int other = searchID(updated.getAccountID());
    if (other >= 0 && other != index) {
        throw std::invalid_argument("accountID " + updated.getAccountID() + " already exists.");
    }
    if (accountTypeList.findByID(updated.getAccountType().getAccountTypeID()) == nullptr) {
        throw std::invalid_argument("accountType does not exist.");
    }
    BankAccount& target = bankAccounts[static_cast<std::size_t>(index)];
    if (other == index) {
        // Ma moi chi khac ma cu ve hoa/thuong (vd sua "A03", nhap lai "a03"):
        // coi nhu giu nguyen ma, giu dung cach viet dang luu ("A03")
        target = BankAccount(target.getAccountID(), updated.getAccountType(),
                             updated.getOwnerName(), updated.getAccountNumber(),
                             updated.getBalance());
    } else {
        target = updated;
    }
    sortAccounts();
    return true;
}

/*
 * Ham: findByID
 * Chuc nang: Lay BankAccount theo ma (de hien du lieu cu khi cap nhat)
 * Tham so: id - ma tai khoan
 * Tra ve: con tro toi tai khoan, nullptr neu khong co
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
const BankAccount* BankAccountList::findByID(const std::string& id) const {
    const int index = searchID(id);
    return index < 0 ? nullptr : &bankAccounts[static_cast<std::size_t>(index)];
}

/*
 * Ham: deposit (mo rong)
 * Chuc nang: Nap tien vao tai khoan
 * Tham so: id - ma tai khoan; amount - so tien nap (> 0)
 * Tra ve: false neu khong tim thay id; nem std::invalid_argument neu amount <= 0
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
bool BankAccountList::deposit(const std::string& id, double amount) {
    const int index = searchID(id);
    if (index < 0) {
        return false;
    }
    if (amount <= 0) {
        throw std::invalid_argument("Deposit amount must be greater than 0.");
    }
    BankAccount& account = bankAccounts[static_cast<std::size_t>(index)];
    account.setBalance(account.getBalance() + amount);
    return true;
}

/*
 * Ham: withdraw (mo rong)
 * Chuc nang: Rut tien, khong cho rut qua so du (balance khong duoc am)
 * Tham so: id - ma tai khoan; amount - so tien rut (> 0, <= so du)
 * Tra ve: false neu khong tim thay id; nem std::invalid_argument neu so tien sai
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
bool BankAccountList::withdraw(const std::string& id, double amount) {
    const int index = searchID(id);
    if (index < 0) {
        return false;
    }
    BankAccount& account = bankAccounts[static_cast<std::size_t>(index)];
    if (amount <= 0) {
        throw std::invalid_argument("Withdraw amount must be greater than 0.");
    }
    if (amount > account.getBalance()) {
        throw std::invalid_argument("Insufficient balance.");
    }
    account.setBalance(account.getBalance() - amount);
    return true;
}

/*
 * Ham: getAll
 * Chuc nang: Tra ve danh sach tai khoan (chi doc) de tinh lai
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
const std::vector<BankAccount>& BankAccountList::getAll() const {
    return bankAccounts;
}

/*
 * Ham: syncAccountType
 * Chuc nang: Sau khi sua mot AccountType (CN 4), cap nhat ban sao AccountType
 *            trong cac BankAccount dang tham chieu ma cu. Neu khong dong bo,
 *            tai khoan van hien ten loai cu, va khi doi ma loai thi luu file
 *            se ghi ma cu khong con ton tai -> lan nap sau bi bo qua (mat du lieu).
 * Tham so: oldTypeID - ma loai truoc khi sua; updated - AccountType moi
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 * Ket qua:Hoan thanh
 */
void BankAccountList::syncAccountType(const std::string& oldTypeID, const AccountType& updated) {
    for (std::size_t i = 0; i < bankAccounts.size(); i++) {
        if (bankAccounts[i].getAccountType().getAccountTypeID() == oldTypeID) {
            bankAccounts[i].setAccountType(updated);
        }
    }
    sortAccounts();
}

/*
 * Ham: listBankAccounts (CN 6)
 * Chuc nang: In danh sach BankAccount da sap xep theo typeName roi accountID
 *            kem tieu de cot BankAccount::screenHeader(); danh sach rong thi bao
 *            "No bank accounts."
 * Tham so: khong
 * Tra ve: khong
 * Nguoi viet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay viet: 23/11/2026; 26/11/2026 in bang screenString() thay toString()
 * Nguoi duyet:
 * Ngay duyet:
 * Ket qua:
 */
void BankAccountList::listBankAccounts() const {
    if (bankAccounts.empty()) {
        std::cout << "No bank accounts.\n";
        return;
    }
    std::cout << BankAccount::screenHeader() << '\n';
    for (const BankAccount& account : bankAccounts) {
        std::cout << account.screenString() << '\n';
    }
    std::cout << "Total: " << bankAccounts.size() << " account(s).\n";
}

/*
 * Ham: printBasedAccountTypeName (CN 7)
 * Chuc nang: In cac BankAccount co typeName CHUA chuoi can tim (mot phan, khong phan
 *            biet hoa/thuong); khong co ket qua thi in thong bao.
 * Tham so: typeName - chuoi can tim (mot phan cua typeName)
 * Nguoi viet: K26DTCN008 - Nguyen Thanh Dat
 * Ngay viet: 22/11/2026
 * Nguoi duyet: K26DTCN107 - Nguyen Thanh Phong
 * Ngay duyet:
 * Ket qua:
 */
void BankAccountList::printBasedAccountTypeName(const std::string& typeName) const {
    const std::string keyword = Utils::toLower(Utils::trim(typeName));
    int found = 0;
    for (const auto& a : bankAccounts) {
        if (Utils::toLower(a.getAccountType().getTypeName()).find(keyword) != std::string::npos) {
            if (found == 0) {
                std::cout << BankAccount::screenHeader() << '\n';
            }
            std::cout << a.screenString() << '\n';
            found++;
        }
    }
    if (found == 0) std::cout << "No BankAccount matches \"" << typeName << "\".\n";
}

// ===================== Menu.cpp =====================
/*
 * File: Menu.cpp
 * Mo ta: Quan ly danh sach Menu (doc/ghi file, them, sua, tim)
 * Nguoi viet: K26DTCN089 - Vu Trong Hanh
 * Ngay viet: 16/11/2026
 * Nguoi sua: K26DTCN115 - Luong Duc Trung, 28/11/2026 (kiem tra menu rong,
 *            xu ly het dau vao va nhap sai trong getChoice)
 */
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

int Menu::getChoice(const std::vector<std::string>& options) {

    // Kiểm tra danh sách menu
    if (options.empty()) {
        throw std::invalid_argument("Menu options cannot be empty.");
    }

    // Hiển thị danh sách menu
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << (i + 1) << ". " << options[i] << '\n';
    }

    int choice;

    std::cout << "Lua chon: ";

    while (true) {

        if (std::cin >> choice) {

            // Xóa phần còn lại của dòng nhập
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            // Kiểm tra lựa chọn
            if (choice >= 1 &&
                choice <= static_cast<int>(options.size())) {
                return choice;
            }

        }
        else {

            // Xử lý khi luồng nhập kết thúc
            if (std::cin.eof()) {
                throw Utils::InputEnded();  // 29/11 Khoi: thong nhat voi Utils.h
            }

            // Xóa trạng thái lỗi
            std::cin.clear();

            // Loại bỏ dữ liệu nhập không hợp lệ
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
        }

        std::cout << "Lua chon khong hop le. Nhap lai: ";
    }
}

// ===================== BankAccountManager.cpp =====================
/*
 * File: BankAccountManager.cpp
 * Mo ta: Cai dat BankAccountManager - vong lap menu, nap file, tich hop cac chuc nang
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet: 23/11/2026
 *
 * Ghi chu chung cho cac ham trong file (de khong lap lai o tung ham):
 *   Nguoi viet: K26DTCN100 - Vu Dang Khoi | Ngay viet: 18/11/2026
 *   Nguoi duyet: K26DTCN028 - Ngo Dinh Tai | Ngay duyet: 23/11/2026 | Ket qua: Hoan thanh
 *   Cac ham CN 2-9, 11 chi lo NHAP LIEU + THONG BAO; xu ly du lieu nam trong
 *   AccountTypeList / BankAccountList do thanh vien phu trach CN do viet.
 */
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
const char* const ACCOUNT_TYPE_FILE = "accounttypes.txt";
const char* const BANK_ACCOUNT_FILE = "bankaccounts.txt";
const int MAX_CHOICE = 14;
}

/*
 * Ham: BankAccountManager (constructor)
 * Chuc nang: Gan bankAccountList voi accountTypeList, chua co thay doi chua luu
 */
BankAccountManager::BankAccountManager()
    : accountTypeList(), bankAccountList(accountTypeList),
      hasUnsavedTypes(false), hasUnsavedAccounts(false) {
}

/*
 * Ham: run
 * Chuc nang: Nap du lieu roi lap: hien menu -> nhap lua chon -> thuc hien.
 *            Loi trong mot chuc nang chi bao loi, khong lam dung chuong trinh.
 *            Het dau vao (Utils::InputEnded) thi thoat, bao neu con thay doi chua luu.
 * Tra ve: 0 khi nguoi dung chon Exit hoac het dau vao
 * Nguoi sua: K26DTCN100 - Vu Dang Khoi, 27/11/2026 (thoat khi het dau vao)
 */
int BankAccountManager::run() {
    loadData();
    bool isRunning = true;
    try {
        while (isRunning) {
            showMenu();
            const int choice = Utils::inputInt("Your choice: ", 0, MAX_CHOICE);
            try {
                isRunning = handleChoice(choice);
            } catch (const Utils::InputEnded&) {
                throw;  // khong nuot loi het dau vao, de thoat vong lap ben ngoai
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << '\n';
            }
        }
    } catch (const Utils::InputEnded&) {
        // 27/11 Khoi: het dau vao (Ctrl+Z/Ctrl+D) thi thoat gon thay vi lap vo han.
        // Khong tu luu (de bai: Exit khong tu ghi file), chi bao ro.
        std::cout << "\nInput ended.";
        if (hasUnsavedTypes || hasUnsavedAccounts) {
            std::cout << " Unsaved changes were NOT saved.";
        }
        std::cout << '\n';
    }
    std::cout << "Goodbye!\n";
    return 0;
}

/*
 * Ham: loadData
 * Chuc nang: Nap accounttypes.txt TRUOC bankaccounts.txt (de giai quyet lien ket
 *            BankAccount.accountType). Bao loi ro neu thieu file.
 */
void BankAccountManager::loadData() {
    if (!accountTypeList.loadFromFile(ACCOUNT_TYPE_FILE)) {
        std::cout << "Error: cannot open " << ACCOUNT_TYPE_FILE
                  << ". Starting with an empty AccountType list.\n";
    }
    if (!bankAccountList.loadFromFile(BANK_ACCOUNT_FILE)) {
        std::cout << "Error: cannot open " << BANK_ACCOUNT_FILE
                  << ". Starting with an empty BankAccount list.\n";
    }
    std::cout << "Loaded " << accountTypeList.getAll().size() << " account type(s) and "
              << bankAccountList.getAll().size() << " bank account(s).\n";
}

/*
 * Ham: showMenu
 * Chuc nang: In menu theo dung thu tu va ten trong de bai (muc 3), them 3 chuc nang mo rong
 */
void BankAccountManager::showMenu() const {
    std::cout << "\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n"
              << " 1. List all AccountTypes\n"
              << " 2. Add a new AccountType\n"
              << " 3. Search AccountType by ID\n"
              << " 4. Update AccountType\n"
              << " 5. Save AccountTypes to accounttypes.txt\n"
              << " 6. List all BankAccounts sorted by typeName\n"
              << " 7. Search BankAccounts by partial typeName\n"
              << " 8. Add a new BankAccount\n"
              << " 9. Remove BankAccount by ID\n"
              << "10. Update BankAccount by ID\n"
              << "11. Save BankAccounts to bankaccounts.txt\n"
              << "----- Extensions -----\n"
              << "12. Deposit money\n"
              << "13. Withdraw money\n"
              << "14. Show yearly interest\n"
              << " 0. Exit\n";
}

/*
 * Ham: handleChoice
 * Chuc nang: Goi chuc nang tuong ung voi lua chon
 * Tham so: choice - so tu 0 den MAX_CHOICE (Utils::inputInt da kiem tra)
 * Tra ve: false khi nguoi dung xac nhan thoat, true de tiep tuc
 */
bool BankAccountManager::handleChoice(int choice) {
    switch (choice) {
        case 1:  listAccountTypes();   break;
        case 2:  addAccountType();     break;
        case 3:  searchAccountType();  break;
        case 4:  updateAccountType();  break;
        case 5:  saveAccountTypes();   break;
        case 6:  listBankAccounts();   break;
        case 7:  searchBankAccounts(); break;
        case 8:  addBankAccount();     break;
        case 9:  removeBankAccount();  break;
        case 10: updateBankAccount();  break;
        case 11: saveBankAccounts();   break;
        case 12: depositMoney();       break;
        case 13: withdrawMoney();      break;
        case 14: showYearlyInterest(); break;
        case 0:  return !confirmExit();
        default: break;
    }
    return true;
}

/*
 * Ham: inputField
 * Chuc nang: Nhap mot truong chuoi: khong rong, khong co ',' (Utils kiem tra)
 *            va khong co '|' (dau phan cach trong file) - nhap sai thi nhap lai
 * Tham so: prompt - cau nhac
 * Tra ve: chuoi hop le
 */
std::string BankAccountManager::inputField(const std::string& prompt) const {
    while (true) {
        const std::string value = Utils::inputNonEmptyString(prompt);
        if (value.find('|') == std::string::npos) {
            return value;
        }
        std::cout << "[Error] Input cannot contain '|'. Please try again.\n";
    }
}

/*
 * Ham: chooseAccountType
 * Chuc nang: Cho nguoi dung chon AccountType tu danh sach; chon sai thi chon lai
 * Tra ve: AccountType da chon; nem std::runtime_error neu danh sach rong
 */
AccountType BankAccountManager::chooseAccountType() const {
    if (accountTypeList.getAll().empty()) {
        throw std::runtime_error("No AccountType available. Please add one first.");
    }
    while (true) {
        std::cout << "--- Choose an AccountType ---\n";
        try {
            return accountTypeList.getUserChoice();
        } catch (const std::runtime_error& e) {
            std::cout << "[Error] " << e.what() << " Please try again.\n";
        }
    }
}

/* Ham: listAccountTypes (CN 1) - Chuc nang: hien toan bo AccountType */
void BankAccountManager::listAccountTypes() const {
    std::cout << "\n--- ACCOUNT TYPES ---\n";
    accountTypeList.listAccountTypes();
}

/*
 * Ham: addAccountType (CN 2)
 * Chuc nang: Nhap AccountType moi; ma trung/rong, ten rong, lai suat sai -> nhap lai
 */
void BankAccountManager::addAccountType() {
    std::string id = inputField("Enter accountTypeID: ");
    while (accountTypeList.searchID(id) >= 0) {
        std::cout << "[Error] ID already exists. Please try again.\n";
        id = inputField("Enter accountTypeID: ");
    }
    const std::string name = inputField("Enter typeName: ");
    const std::string currency = inputField("Enter currency: ");
    const double rate = Utils::inputDouble("Enter interestRate (e.g. 0.045): ", 0, true);
    accountTypeList.addAccountType(AccountType(id, name, currency, rate));
    hasUnsavedTypes = true;
    std::cout << "AccountType added.\n";
}

/* Ham: searchAccountType (CN 3) - Chuc nang: tim AccountType theo ma */
void BankAccountManager::searchAccountType() const {
    const std::string id = inputField("Enter accountTypeID to search: ");
    const AccountType* found = accountTypeList.findByID(id);
    if (found == nullptr) {
        std::cout << "AccountType " << id << " not found.\n";
        return;
    }
    std::cout << "Found: " << found->toString() << '\n';
}

/*
 * Ham: updateAccountType (CN 4)
 * Chuc nang: Sua AccountType theo ma; ma moi khong duoc trung ma khac.
 *            Dong bo lai cac BankAccount dang dung loai nay (syncAccountType).
 */
void BankAccountManager::updateAccountType() {
    const std::string oldId = inputField("Enter accountTypeID to update: ");
    const AccountType* current = accountTypeList.findByID(oldId);
    if (current == nullptr) {
        std::cout << "Error: AccountType " << oldId << " not found.\n";
        return;
    }
    std::cout << "Current: " << current->toString() << '\n';
    // Ma dang luu (vd "T01"): nguoi dung co the go "t01" vi searchID khong phan biet hoa/thuong
    const std::string storedId = current->getAccountTypeID();
    std::string newId = inputField("Enter new accountTypeID: ");
    while (accountTypeList.searchID(newId) >= 0 && accountTypeList.findByID(newId) != current) {
        std::cout << "[Error] ID already exists. Please try again.\n";
        newId = inputField("Enter new accountTypeID: ");
    }
    const std::string name = inputField("Enter new typeName: ");
    const std::string currency = inputField("Enter new currency: ");
    const double rate = Utils::inputDouble("Enter new interestRate: ", 0, true);
    const AccountType updated(newId, name, currency, rate);
    if (!accountTypeList.updateAccountType(oldId, updated)) {
        std::cout << "Error: update failed.\n";
        return;
    }
    bankAccountList.syncAccountType(storedId, updated);
    hasUnsavedTypes = true;
    hasUnsavedAccounts = true;
    std::cout << "AccountType updated.\n";
}

/* Ham: saveAccountTypes (CN 5) - Chuc nang: ghi danh sach AccountType ra file */
void BankAccountManager::saveAccountTypes() {
    if (!accountTypeList.saveToFile(ACCOUNT_TYPE_FILE)) {
        std::cout << "Error: cannot write " << ACCOUNT_TYPE_FILE << ".\n";
        return;
    }
    hasUnsavedTypes = false;
    std::cout << "Saved AccountTypes to " << ACCOUNT_TYPE_FILE << ".\n";
}

/* Ham: listBankAccounts (CN 6) - Chuc nang: hien BankAccount theo typeName roi accountID */
void BankAccountManager::listBankAccounts() const {
    std::cout << "\n--- BANK ACCOUNTS (ID | typeName | owner | number | balance) ---\n";
    bankAccountList.listBankAccounts();
}

/* Ham: searchBankAccounts (CN 7) - Chuc nang: loc BankAccount theo typeName */
void BankAccountManager::searchBankAccounts() const {
    const std::string keyword = inputField("Enter (part of) typeName: ");
    std::cout << "\n--- SEARCH RESULT ---\n";
    bankAccountList.printBasedAccountTypeName(keyword);
}

/*
 * Ham: addBankAccount (CN 8)
 * Chuc nang: Nhap BankAccount moi, chon AccountType tu menu; ma trung -> nhap lai,
 *            so du am -> nhap lai
 */
void BankAccountManager::addBankAccount() {
    const AccountType type = chooseAccountType();
    std::string id = inputField("Enter accountID: ");
    while (bankAccountList.searchID(id) >= 0) {
        std::cout << "[Error] ID already exists. Please try again.\n";
        id = inputField("Enter accountID: ");
    }
    const std::string owner = inputField("Enter ownerName: ");
    const std::string number = inputField("Enter accountNumber: ");
    const double balance = Utils::inputDouble("Enter balance: ", 0, false);
    bankAccountList.addBankAccount(BankAccount(id, type, owner, number, balance));
    hasUnsavedAccounts = true;
    std::cout << "BankAccount added.\n";
}

/* Ham: removeBankAccount (CN 9) - Chuc nang: xoa BankAccount theo ma */
void BankAccountManager::removeBankAccount() {
    const std::string id = inputField("Enter accountID to remove: ");
    if (!bankAccountList.removeBankAccount(id)) {
        std::cout << "Error: accountID " << id << " not found.\n";
        return;
    }
    hasUnsavedAccounts = true;
    std::cout << "BankAccount " << id << " removed.\n";
}

/*
 * Ham: updateBankAccount (CN 10)
 * Chuc nang: Sua BankAccount theo ma. Ma khong ton tai -> bao loi, ve menu.
 *            Ma moi trung ma khac, so du am, chon loai sai -> nhap lai.
 *            BankAccountList::updateBankAccount kiem tra rang buoc lan cuoi.
 */
void BankAccountManager::updateBankAccount() {
    const std::string oldId = inputField("Enter accountID to update: ");
    const BankAccount* current = bankAccountList.findByID(oldId);
    if (current == nullptr) {
        std::cout << "Error: accountID " << oldId << " not found.\n";
        return;
    }
    std::cout << "Current: " << current->screenString() << '\n';
    std::string newId = inputField("Enter new accountID: ");
    // So sanh theo con tro (nhu updateAccountType): go "a01" de giu ma "A01" khong bi bao trung
    while (bankAccountList.searchID(newId) >= 0 && bankAccountList.findByID(newId) != current) {
        std::cout << "[Error] ID already exists. Please try again.\n";
        newId = inputField("Enter new accountID: ");
    }
    const AccountType type = chooseAccountType();
    const std::string owner = inputField("Enter new ownerName: ");
    const std::string number = inputField("Enter new accountNumber: ");
    const double balance = Utils::inputDouble("Enter new balance: ", 0, false);
    bankAccountList.updateBankAccount(oldId, BankAccount(newId, type, owner, number, balance));
    hasUnsavedAccounts = true;
    std::cout << "BankAccount updated.\n";
}

/* Ham: saveBankAccounts (CN 11) - Chuc nang: ghi danh sach BankAccount ra file */
void BankAccountManager::saveBankAccounts() {
    if (!bankAccountList.saveToFile(BANK_ACCOUNT_FILE)) {
        std::cout << "Error: cannot write " << BANK_ACCOUNT_FILE << ".\n";
        return;
    }
    hasUnsavedAccounts = false;
    std::cout << "Saved BankAccounts to " << BANK_ACCOUNT_FILE << ".\n";
}

/* Ham: depositMoney (mo rong 12) - Chuc nang: nap tien (> 0) vao tai khoan */
void BankAccountManager::depositMoney() {
    const std::string id = inputField("Enter accountID: ");
    if (bankAccountList.findByID(id) == nullptr) {
        std::cout << "Error: accountID " << id << " not found.\n";
        return;
    }
    const double amount = Utils::inputDouble("Enter amount to deposit: ", 0, true);
    bankAccountList.deposit(id, amount);
    hasUnsavedAccounts = true;
    std::cout << "New balance: " << bankAccountList.findByID(id)->screenString() << '\n';
}

/* Ham: withdrawMoney (mo rong 13) - Chuc nang: rut tien, khong vuot qua so du */
void BankAccountManager::withdrawMoney() {
    const std::string id = inputField("Enter accountID: ");
    const BankAccount* account = bankAccountList.findByID(id);
    if (account == nullptr) {
        std::cout << "Error: accountID " << id << " not found.\n";
        return;
    }
    std::cout << "Current: " << account->screenString() << '\n';
    const double amount = Utils::inputDouble("Enter amount to withdraw: ", 0, true);
    bankAccountList.withdraw(id, amount);
    hasUnsavedAccounts = true;
    std::cout << "New balance: " << bankAccountList.findByID(id)->screenString() << '\n';
}

/*
 * Ham: showYearlyInterest (mo rong 14)
 * Chuc nang: Tinh tien lai 1 nam = balance * interestRate cho tung tai khoan.
 *            interestRate la ty le theo de bai (0.045 = 4.5%). Chi hien thi,
 *            khong sua so du.
 */
void BankAccountManager::showYearlyInterest() const {
    std::cout << "\n--- YEARLY INTEREST (balance x interestRate) ---\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const BankAccount& account : bankAccountList.getAll()) {
        const double rate = account.getAccountType().getInterestRate();
        std::cout << account.getAccountID() << " | " << account.getOwnerName()
                  << " | balance " << account.getBalance() << " | rate " << rate * 100
                  << "% | interest " << account.getBalance() * rate << '\n';
    }
    std::cout.unsetf(std::ios::floatfield);
}

/*
 * Ham: confirmExit (0)
 * Chuc nang: De bai yeu cau Exit KHONG tu ghi de du lieu. Neu con thay doi chua
 *            luu (CN 5 / CN 11) thi canh bao va hoi lai.
 * Tra ve: true neu thoat
 */
bool BankAccountManager::confirmExit() const {
    if (!hasUnsavedTypes && !hasUnsavedAccounts) {
        return true;
    }
    std::cout << "Warning: you have unsaved changes"
              << (hasUnsavedTypes ? " [AccountTypes: use 5]" : "")
              << (hasUnsavedAccounts ? " [BankAccounts: use 11]" : "") << ".\n";
    while (true) {
        std::cout << "Exit without saving? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin, answer)) {
            return true;
        }
        answer = Utils::toLower(Utils::trim(answer));
        if (answer == "y" || answer == "n") {
            return answer == "y";
        }
        std::cout << "[Error] Please enter y or n.\n";
    }
}

// ===================== main.cpp =====================
/*
 * File: main.cpp
 * Mo ta: Diem vao chuong trinh BankAccountPrj - giao toan bo cho BankAccountManager
 * Nguoi viet: K26DTCN100 - Vu Dang Khoi
 * Ngay viet: 18/11/2026
 * Nguoi duyet: K26DTCN028 - Ngo Dinh Tai
 * Ngay duyet:23/11/2026
 */
int main() {
    BankAccountManager manager;
    return manager.run();
}
