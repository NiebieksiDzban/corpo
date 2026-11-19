#include <iostream>
#include <fstream>
#include <vector>
#include <windows.h>
#include <bits/stdc++.h>

using namespace std;

static int get_file_content(const string &file_path, vector<int> &list) {
    printf("[1/?] Analizowanie wartości\n");
    ifstream inputData(file_path);

    if (!inputData) {
        std::cerr << "Wystąpił błąd podczas otwierania pliku!" << std::endl;
        return 1;
    }

    for (;;) {
        string p;
        char* end;

        getline (inputData, p);


        const long employee_id = strtol(p.c_str(), &end, 10);
        if (p == end) {
            break;
        }
        const bool range_error = errno == ERANGE;
        list.push_back(employee_id);
        if (range_error)
            printf("\n --> Wystąpił błąd zakresu. Linia: %s \n", p.c_str());
        p = end;
    }

    inputData.close();
    return 0;
}

static int parse_data(map<int, vector<int>> &subordinates, const vector<int> &data) {
    printf("[2/?] Przygotowanie danych\n");
    try {
        for (int i = 0; i < data.size(); i++) {
            if (data[i] == 0) {
                continue;
            }
            if (subordinates[data[i]].empty()) {
                subordinates[data[i]] = vector<int>();
            }

            subordinates[data[i]].push_back(i+1);
        }
    } catch (exception &e) {
        return 1;
    }

    return 0;
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const string file_path = R"(C:\Users\maxrl\CLionProjects\corpo\korpo_przyklad.txt)";
    vector<int> data;

    if (get_file_content(file_path, data)) {
        printf("-------------- Błąd podczas analizowania pliku! --------------");
        return 1;
    }

    map<int, vector<int>> subordinates;

    if (parse_data(subordinates, data)) {
        printf("-------------- Błąd podczas przygotowywania danych! --------------");
        return 1;
    }

    const int just_employees = static_cast<int>(data.size() - subordinates.size());
    cout << just_employees << endl;
    return 0;
}
