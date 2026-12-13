#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <regex>
#include <string>
#include <vector>
#include <windows.h>

class File {
private:
    std::string name;
    int year, month, day;
    long long size;

public:
    File(const std::string& name, int year, int month, int day, long long size)
        : name(name), year(year), month(month), day(day), size(size) {}

    void print(std::ostream& out) const {
        out << "Íàçâàíèå ôàéëà: " << name << ", Äàòà ñîçäàíèÿ: "
            << std::setfill('0') << std::setw(2) << day << "."
            << std::setw(2) << month << "." << std::setw(4) << year
            << ", Ðàçìåð: " << size << " áàéò" << std::endl;
    }
    bool createdOn(int y, int m, int d) const {
        return year == y && month == m && day == d;
    }
};

bool RegSearch(std::string& text, const std::regex& re, std::vector<std::string>& groups) {
    std::smatch match;
    if (!std::regex_search(text, match, re)) {
        return false;
    }
    groups.clear();
    for (size_t i = 1; i < match.size(); ++i) {
        groups.push_back(match[i].str());
    }
    text.erase(match.position(0), match.length(0));
    return true;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    namespace ch = std::chrono;

    std::ifstream fin("input.txt");
    if (!fin) {
        std::cout << "Îøèáêà: íå óäàëîñü îòêðûòü input.txt" << std::endl;
        return 1;
    }
    std::ofstream fout("input1.txt");
    if (!fout) {
        std::cout << "Îøèáêà: íå óäàëîñü ñîçäàòü input1.txt" << std::endl;
        return 1;
    }

    const std::regex nameRe(R"re("([^"]+)")re");
    const std::regex dateRe(R"re(([0-9]{4})[.-]([0-9]{1,2})[.-]([0-9]{1,2}))re");
    const std::regex sizeRe(R"re(([0-9]{1,18}))re");

    std::list<File> files;
    std::string line;
    int lineNumber = 0;

    while (std::getline(fin, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        std::vector<std::string> nameParts, dateParts, sizeParts;
        if (!RegSearch(line, nameRe, nameParts)) {
            std::cout << "Ñòðîêà " << lineNumber << ": íå íàéäåíî èìÿ" << std::endl;
            continue;
        }
        if (!RegSearch(line, dateRe, dateParts)) {
            std::cout << "Ñòðîêà " << lineNumber << ": íå íàéäåíà äàòà" << std::endl;
            continue;
        }
        if (!RegSearch(line, sizeRe, sizeParts)) {
            std::cout << "Ñòðîêà " << lineNumber << ": íå íàéäåí ðàçìåð" << std::endl;
            continue;
        }
        if (line.find_first_not_of(" \t\r") != std::string::npos) {
            std::cout << "Ñòðîêà " << lineNumber << ": ëèøíèå ñèìâîëû" << std::endl;
            continue;
        }

        int y = std::stoi(dateParts[0]);
        int m = std::stoi(dateParts[1]);
        int d = std::stoi(dateParts[2]);

        if (!ch::year_month_day{ ch::year{y}, ch::month{static_cast<unsigned>(m)},
                                ch::day{static_cast<unsigned>(d)} }.ok()) {
            std::cout << "Ñòðîêà " << lineNumber << ": òàêîé äàòû íåò" << std::endl;
            continue;
        }

        files.emplace_back(nameParts[0], y, m, d, std::stoll(sizeParts[0]));
    }
    std::cout << "Filtr po date sozdaniya (GGGG.MM.DD; Enter - pokazat vse): ";
    std::string filterLine;
    std::getline(std::cin, filterLine);

    bool useDateFilter = false;
    int fy = 0, fm = 0, fd = 0;
    if (!filterLine.empty()) {
        std::vector<std::string> fp;
        if (RegSearch(filterLine, dateRe, fp)) {
            fy = std::stoi(fp[0]);
            fm = std::stoi(fp[1]);
            fd = std::stoi(fp[2]);
            useDateFilter = ch::year_month_day{ ch::year{fy}, ch::month{static_cast<unsigned>(fm)},
                                                ch::day{static_cast<unsigned>(fd)} }.ok();
        }
        if (!useDateFilter) {
            std::cout << "Некорректная дата, фильтр не применён" << std::endl;
        }
    }

    std::cout << "ôàéëîâ ïðî÷èòàíî: " << files.size() << "\n";
    int shown = 0;
    for (const File& file : files) {
        if (useDateFilter && !file.createdOn(fy, fm, fd)) continue;
        file.print(std::cout);
        file.print(fout);
        ++shown;
    }
    std::cout << "Показано файлов: " << shown << " из " << files.size() << "\n";
    fout << "Показано файлов: " << shown << " из " << files.size() << "\n";
    return 0;
}
