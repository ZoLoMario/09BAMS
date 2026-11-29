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
