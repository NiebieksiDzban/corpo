#include <iostream>
#include <fstream>
#include <vector>
#include <windows.h>
#include <bits/stdc++.h>

using namespace std;

static int get_file_content(const string &file_path, vector<int> &list) {
    printf("[1/3] Analizowanie wartości\n");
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
    printf("[2/3] Przygotowanie danych\n");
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

static pair<int, int> manager_with_max_subs(map<int, vector<int>> &subordinates) {
    const auto best_it = max_element(
        subordinates.begin(),
        subordinates.end(),
        [](const auto &a, const auto &b) {
            return a.second.size() < b.second.size();
        }
    );

    const map<int, int>::iterator out;


    return {best_it->first, static_cast<int>(best_it->second.size())};
}

static pair<int, int> biggest_manager_tree(const vector<int> &data) {
    int max_managers = 0;
    vector<int> all_managers;

    for (int i = 0; i < data.size(); i++) {
        int ile = 0;
        int aktualny = data[i];
        while (aktualny != 0) {
            aktualny = data[aktualny - 1];
            ile += 1;
        }

        all_managers.push_back(ile);
        if (max_managers < ile) {
            max_managers = ile;
        }
    }

    int sum = 0;
    for (const int n : all_managers) {
        if (n == max_managers) {
            sum += 1;
        }
    }

    return {max_managers, sum};
}

static int save_to_file(const string &file_path, const tuple<int, pair<int, int>, pair<int, int>> &data) {
    printf("[3/3] Zapisywanie danych do pliku\n");
    ofstream outputData(file_path);

    if (!outputData) {
        std::cerr << "Wystąpił błąd podczas otwierania pliku!" << std::endl;
        return 1;
    };

    outputData << "4.2: " << std::get<0>(data) << endl;
    outputData << "4.3: " << std::get<1>(data).first << " " << std::get<1>(data).second << endl;
    outputData << "4.4: " << std::get<2>(data).first << " " << std::get<2>(data).second << endl;

    outputData.close();
    return 0;
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const string file_path = R"(C:\Users\maxrl\CLionProjects\corpo\korpo.txt)";
    const string save_path = R"(wyniki4.txt)";

    vector<int> file_content;

    if (get_file_content(file_path, file_content)) {
        printf("-------------- Błąd podczas analizowania pliku! --------------");
        return 1;
    }

    map<int, vector<int>> subordinates;

    if (parse_data(subordinates, file_content)) {
        printf("-------------- Błąd podczas przygotowywania danych! --------------");
        return 1;
    }

    if (subordinates.empty()) return 1;

    // Zad 4.2
    const auto just_employees = static_cast<int>(file_content.size() - subordinates.size());
    //printf("%d \n", just_employees);

    // Zad 4.3
    const auto [manager_id, max_sub_count] = manager_with_max_subs(subordinates);
    //printf("%d %d \n", manager_id, max_sub_count);

    // Zad 4.4
    const auto [max_manager, sum] = biggest_manager_tree(file_content);
    //printf("%d %d \n", max_manager, sum);

    tuple<int, pair<int, int>, pair<int, int>> data;
    std::get<0>(data) = just_employees;
    std::get<1>(data) = make_pair(manager_id, max_sub_count);
    std::get<2>(data) = make_pair(max_manager, sum);

    if (save_to_file(save_path, data)) {
        printf("-------------- Błąd podczas zapisywania danych! --------------");
        return 1;
    };

    return 0;
}