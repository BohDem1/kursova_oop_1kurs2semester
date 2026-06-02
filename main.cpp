#include "classes.h"
#include <Windows.h>
#include <iostream>

void saveToFile() {
    PersonManager& pm = PersonManager::getInstance();
    AppointmentManager& am = AppointmentManager::getInstance();

    std::ofstream file("people.txt");
    for (const auto& pair : pm.getPeople()) {
        Person* p = pair.second;
        if (p->isAdmin()) file << "A," << p->id << "," << p->name << "," << p->phone << "\n";
        else if (p->isDoctor()) {
            Doctor* d = dynamic_cast<Doctor*>(p);
            file << "D," << d->id << "," << d->name << "," << d->phone << "," << d->occupation << "\n";
        }
        else file << "P," << p->id << "," << p->name << "," << p->phone << "\n";
    }
    file.close();

    std::ofstream file2("appointments.txt");
    for (const auto& pair : am.getValues()) {
        Appointment* a = pair.second;
        file2 << a->getId() << "," << a->getPatientId() << "," << a->getDoctorId() << "," << a->getDate() << "\n";
    }
    file2.close();
}

void loadFromFile() {
    std::ifstream file("people.txt");
    std::ifstream file2("appointments.txt");
    PersonManager& pm = PersonManager::getInstance();
    AppointmentManager& am = AppointmentManager::getInstance();

    if (!file.is_open()) { std::cerr << "Файла не існує (people.txt)\n"; return; }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) tokens.push_back(token);
        if (tokens.size() < 4) continue;

        std::string role = tokens[0];
        try {
            int id = std::stoi(tokens[1]);
            if (role == "A") pm.createAdmin(tokens[2], tokens[3], id);
            else if (role == "D") {
                std::string occ = (tokens.size() >= 5) ? tokens[4] : "Лікар";
                pm.createDoctor(tokens[2], tokens[3], occ, id);
            }
            else if (role == "P") pm.createPatient(tokens[2], tokens[3], id);
        }
        catch (...) { continue; }
    }

    if (!file2.is_open()) return;

    while (std::getline(file2, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) tokens.push_back(token);
        if (tokens.size() < 4) continue;

        try {
            int app_id = std::stoi(tokens[0]);
            int p_id = std::stoi(tokens[1]);
            int d_id = std::stoi(tokens[2]);
            std::string time = tokens[3];
            am.createAppointment(app_id, p_id, d_id, time);
        }
        catch (...) { continue; }
    }
    file.close(); file2.close();
}

void printSchedule(Doctor* d, const std::vector<std::string>& dates) {
    std::vector<std::string> hours = { "10:30", "11:00", "11:30", "12:00", "12:30", "13:00", "13:30", "14:00", "14:30", "15:00", "15:30", "16:00", "16:30", "17:00" };
    std::cout << "╔══════════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╦═════╗\n";
    std::cout << "║          ║";
    for (auto str : hours)
    {
        std::cout << str << "║";
    }
    for (auto date : dates) {
        std::cout << "\n╠══════════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╬═════╣\n";
        std::cout << "║" << date << "║";
        for (auto hour : hours) {
            if (d->isFreeOn(date + " " + hour)) std::cout << "  є  ║";
            else std::cout << "зайн.║";
        }
    }
    std::cout << "\n╚══════════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╩═════╝\n";
}

bool checkInput(int& choice) {
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "❌ Помилка вводу! Будь ласка, введіть число.\n";
        system("pause");
        return false;
    }
    std::cin.ignore(10000, '\n');
    return true;
}

void adminMenu(Admin* a) {
    PersonManager& pm = PersonManager::getInstance();
    while (true) {
        system("cls");
        std::cout << "\n=== Меню Адміністратора ===\n";
        std::cout << "[1] Вийти з профіля\n[2] Список користувачів\n[3] Створити користувача\n[4] Редагувати користувача\n[5] Персональні дані\n[6] Видалити користувача\nВибір: ";

        int choice;
        if (!checkInput(choice)) continue;

        system("cls");

        switch (choice) {
        case 1:
            return;

        case 2: {
            std::cout << "\n--- Всі користувачі ---\n";
            for (const auto& pair : pm.getPeople()) {
                std::string role = pair.second->isAdmin() ? "[Адмін]" : (pair.second->isDoctor() ? "[Лікар]" : "[Пацієнт]");
                std::cout << "ID: " << pair.first << " | " << role << " " << pair.second->name << " | " << pair.second->phone << "\n";
            }
            system("pause");
            break;
        }

        case 3: {
            std::cout << "Кого створити? (1 - Пацієнт, 2 - Лікар, 3 - Адмін, 0 - Відміна): ";
            int roleType;
            if (!checkInput(roleType)) continue;

            if (roleType == 0) continue;
            if (roleType < 1 || roleType > 3) {
                std::cout << "❌ Невідомий тип користувача!\n";
                system("pause");
                continue;
            }

            std::cout << "Ім'я або 0 для відміни: ";
            std::string name; std::getline(std::cin, name);
            if (name == "0") continue;

            std::cout << "Телефон або 0 для відміни: ";
            std::string phone; std::getline(std::cin, phone);
            if (phone == "0") continue;

            if (roleType == 1) pm.createPatient(name, phone);
            else if (roleType == 2) {
                std::cout << "Спеціальність (наприклад 'Хірург', або 0 для відміни): ";
                std::string occ; std::getline(std::cin, occ);
                if (occ == "0") continue;
                pm.createDoctor(name, phone, occ);
            }
            else if (roleType == 3) pm.createAdmin(name, phone);

            saveToFile();
            std::cout << "✅ Користувача створено!\n";
            system("pause");
            break;
        }

        case 4: {
            std::cout << "\n--- Список користувачів ---\n";
            for (const auto& pair : pm.getPeople()) {
                std::string role = pair.second->isAdmin() ? "[Адмін]" : (pair.second->isDoctor() ? "[Лікар]" : "[Пацієнт]");
                std::cout << "ID: " << pair.first << " | " << role << " " << pair.second->name << " | " << pair.second->phone << "\n";
            }

            std::cout << "\nВведіть ID користувача (або 0 для відміни): ";
            int uid;
            if (!checkInput(uid)) continue;
            if (uid == 0) continue;

            Person* target = pm.getPerson(uid);
            if (!target) {
                std::cout << "❌ Не знайдено!\n";
                system("pause");
                continue;
            }

            std::cout << "Нове ім'я (наприклад 'Петров Петро', поточне: " << target->name << ", або 0 для відміни): ";
            std::string nName; std::getline(std::cin, nName);
            if (nName == "0") continue;

            std::cout << "Новий телефон (поточний: " << target->phone << ", або 0 для відміни): ";
            std::string nPhone; std::getline(std::cin, nPhone);
            if (nPhone == "0") continue;

            target->name = nName;
            target->phone = nPhone;

            if (target->isDoctor()) {
                Doctor* dTarget = dynamic_cast<Doctor*>(target);
                std::cout << "Нова спеціальність (наприклад 'Хірург', поточна: " << dTarget->occupation << ", або 0 для відміни): ";
                std::string nOcc; std::getline(std::cin, nOcc);
                if (nOcc == "0") continue;
                dTarget->occupation = nOcc;
            }
            saveToFile();
            std::cout << "✅ Дані оновлено!\n";
            system("pause");
            break;
        }

        case 5: {
            std::cout << "\nІм'я: " << a->name << "\nТелефон: " << a->phone << "\nРоль: Головний Адмін\n\n";
            system("pause");
            break;
        }

        case 6: {
            std::cout << "\n--- Список користувачів ---\n";
            for (const auto& pair : pm.getPeople()) {
                std::string role = pair.second->isAdmin() ? "[Адмін]" : (pair.second->isDoctor() ? "[Лікар]" : "[Пацієнт]");
                std::cout << "ID: " << pair.first << " | " << role << " " << pair.second->name << " | " << pair.second->phone << "\n";
            }

            std::cout << "\nВведіть ID користувача для видалення (або 0 для відміни): ";
            int uid;
            if (!checkInput(uid)) continue;
            if (uid == 0) continue;

            if (uid == a->id) {
                std::cout << "❌ Ви не можете видалити самий себе!\n";
                system("pause");
                continue;
            }

            Person* target = pm.getPerson(uid);
            if (!target) {
                std::cout << "❌ Користувача не знайдено!\n";
                system("pause");
                continue;
            }

            AppointmentManager& am = AppointmentManager::getInstance();
            std::vector<int> appsToDelete;

            std::cout << "\n--- Видалені записи ---\n";
            bool hasDeletedApps = false;

            for (const auto& pair : am.getValues()) {
                Appointment* app = pair.second;
                if (app->getPatientId() == uid || app->getDoctorId() == uid) {
                    appsToDelete.push_back(app->getId());
                    hasDeletedApps = true;

                    std::string otherPersonName = "";
                    if (app->getPatientId() == uid) {
                        Person* doc = pm.getPerson(app->getDoctorId());
                        otherPersonName = doc ? " (Лікар: " + doc->name + ")" : "";
                    }
                    else {
                        Person* pat = pm.getPerson(app->getPatientId());
                        otherPersonName = pat ? " (Пацієнт: " + pat->name + ")" : "";
                    }

                    std::cout << "[-] ID Запису: " << app->getId()
                        << " | Дата: " << app->getDate()
                        << otherPersonName << "\n";
                }
            }

            if (!hasDeletedApps) {
                std::cout << "(Записів не знайдено)\n";
            }

            for (int appId : appsToDelete) {
                Appointment* app = am.getAppointment(appId);
                if (app) {
                    if (app->getPatientId() == uid) {
                        Doctor* d = dynamic_cast<Doctor*>(pm.getPerson(app->getDoctorId()));
                        if (d) d->removeAppointment(app);
                    }
                    else if (app->getDoctorId() == uid) {
                        Patient* p = dynamic_cast<Patient*>(pm.getPerson(app->getPatientId()));
                        if (p) p->removeAppointment(app);
                    }
                    am.removeAppointment(appId);
                }
            }

            pm.removePerson(uid);
            saveToFile();

            std::cout << "\n✅ Користувача та всі його записи успішно видалено!\n";
            system("pause");
            break;
        }

        default:
            std::cout << "❌ Невірний вибір. Спробуйте ще раз.\n";
            system("pause");
            break;
        }
    }
}

void patientMenu(Patient* p) {
    PersonManager& pm = PersonManager::getInstance();
    AppointmentManager& am = AppointmentManager::getInstance();
    while (true) {
        system("cls");
        std::cout << "\n=== Меню Пацієнта ===\n";
        std::cout << "[1] Вийти з профіля\n[2] Записатися до лікаря\n[3] Мої прийоми\n[4] Персональні дані\nВибір: ";

        int choice;
        if (!checkInput(choice)) continue;

        system("cls");

        switch (choice) {
        case 1:
            return;

        case 2: {
            std::cout << "\n--- Доступні лікарі ---\n";
            for (const auto& pair : pm.getPeople()) {
                if (pair.second->isDoctor()) {
                    std::cout << "ID: " << pair.first << " | " << pair.second->name << " (" << dynamic_cast<Doctor*>(pair.second)->occupation << ")\n";
                }
            }
            std::cout << "\nВведіть ID лікаря (або 0 для відміни): ";
            int docId;
            if (!checkInput(docId)) continue;
            if (docId == 0) continue;

            Doctor* d = dynamic_cast<Doctor*>(pm.getPerson(docId));
            if (!d) {
                std::cout << "❌ Лікаря не знайдено!\n";
                system("pause");
                continue;
            }

            std::vector<std::string> dates = { "15.06.2026", "16.06.2026", "17.06.2026", "18.06.2026", "19.06.2026", "20.06.2026", "21.06.2026" };
            printSchedule(d, dates);

            std::cout << "\nВведіть дату та час (формат: 15.06.2026 11:00, або 0 для відміни): ";
            std::string date, time;
            std::cin >> date;
            if (date == "0") continue;
            std::cin >> time;
            std::string full_time = date + " " + time;

            if (!d->isFreeOn(full_time)) std::cout << "❌ Час вже зайнятий!\n";
            else {
                am.createAppointment(p->id, docId, full_time);
                saveToFile();
                std::cout << "✅ Записано!\n";
            }
            system("pause");
            break;
        }

        case 3: {
            auto apps = p->getAppointments();
            if (apps.empty()) {
                std::cout << "Записів немає.\n";
                system("pause");
                continue;
            }

            std::cout << "\n--- Ваші записи ---\n";
            int idx = 1;
            for (auto app : apps) {
                std::cout << "[" << idx++ << "] " << app->getDate() << " - Лікар: " << pm.getPerson(app->getDoctorId())->name << "\n";
            }
            std::cout << "\nСкасувати запис? (Номер або 0 для виходу): ";

            int cancelIdx;
            if (!checkInput(cancelIdx)) continue;
            if (cancelIdx == 0) continue;

            if (cancelIdx > 0 && cancelIdx <= apps.size()) {
                Appointment* toCancel = apps[cancelIdx - 1];
                dynamic_cast<Doctor*>(pm.getPerson(toCancel->getDoctorId()))->removeAppointment(toCancel);
                p->removeAppointment(toCancel);
                am.removeAppointment(toCancel->getId());
                saveToFile();
                std::cout << "✅ Скасовано!\n";
            }
            system("pause");
            break;
        }

        case 4: {
            std::cout << "\nІм'я: " << p->name << "\nТелефон: " << p->phone << "\n\n";
            std::cout << "[1] Редагувати дані\n[0] Назад\nВибір: ";

            int editChoice;
            if (!checkInput(editChoice)) continue;
            if (editChoice == 1) {
                std::cout << "Нове ПІБ або 0 для відміни: ";
                std::string nName; std::getline(std::cin, nName);
                if (nName == "0") continue;

                std::cout << "Новий телефон або 0 для відміни: ";
                std::string nPhone; std::getline(std::cin, nPhone);
                if (nPhone == "0") continue;

                p->name = nName;
                p->phone = nPhone;
                saveToFile();
                std::cout << "✅ Дані оновлено!\n";
                system("pause");
            }
            break;
        }

        default:
            std::cout << "❌ Невірний вибір.\n";
            system("pause");
            break;
        }
    }
}

void doctorMenu(Doctor* d) {
    PersonManager& pm = PersonManager::getInstance();
    while (true) {
        system("cls");
        std::cout << "\n=== Меню Лікаря ===\n";
        std::cout << "[1] Вийти з профіля\n[2] Мої пацієнти\n[3] Мій розклад на сьогодні\n[4] Мої персональні дані\nВибір: ";

        int choice;
        if (!checkInput(choice)) continue;

        system("cls");

        switch (choice) {
        case 1:
            return;

        case 2: {
            std::map<int, int> pCounts;
            for (auto app : d->getAppointments()) pCounts[app->getPatientId()]++;

            std::cout << "\n--- Мої пацієнти ---\n";
            if (pCounts.empty()) std::cout << "Пацієнтів немає.\n";
            for (auto pair : pCounts) std::cout << "- " << pm.getPerson(pair.first)->name << " (Прийомів: " << pair.second << ")\n";
            std::cout << "\n";
            system("pause");
            break;
        }

        case 3: {
            std::vector<std::string> today = { "15.06.2026" };
            printSchedule(d, today);
            system("pause");
            break;
        }

        case 4: {
            std::cout << "\nІм'я: " << d->name << "\nТелефон: " << d->phone << "\nСпеціальність: " << d->occupation << "\n\n";
            system("pause");
            break;
        }

        default:
            std::cout << "❌ Невірний вибір.\n";
            system("pause");
            break;
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    loadFromFile();

    PersonManager& pm = PersonManager::getInstance();

    while (true) {
        system("cls");
        std::cout << "\n================================\n   ВІТАЄМО В СИСТЕМІ КЛІНІКИ\n================================\n";
        std::cout << "[1] Увійти за ID\n[2] Зареєструватися як пацієнт\n[0] Вийти з програми\nВибір: ";

        int action;
        if (!checkInput(action)) continue;

        if (action == 0) break;

        system("cls");

        if (action == 2) {
            std::cout << "Введіть ваш ПІБ (або 0 для відміни): ";
            std::string name; std::getline(std::cin, name);
            if (name == "0") continue;

            std::cout << "Введіть телефон або 0 для відміни: ";
            std::string phone; std::getline(std::cin, phone);
            if (phone == "0") continue;

            Patient* newP = pm.createPatient(name, phone);
            saveToFile();

            std::cout << "\n✅ Реєстрація успішна! Ваш ID: " << newP->id << "\n\n";
            system("pause");

            patientMenu(newP);
        }
        else if (action == 1) {
            std::cout << "\n--- Користувачі в базі ---\n";
            for (const auto& pair : pm.getPeople()) {
                std::string role = pair.second->isAdmin() ? "[Адмін]" : (pair.second->isDoctor() ? "[Лікар]" : "[Пацієнт]");
                std::cout << "ID: " << pair.first << " - " << pair.second->name << " " << role << "\n";
            }
            std::cout << "\nВведіть ваш ID для входу (або 0 для відміни): ";

            int loginId;
            if (!checkInput(loginId)) continue;
            if (loginId == 0) continue;

            Person* user = pm.getPerson(loginId);
            if (!user) {
                std::cout << "❌ Користувача не знайдено!\n";
                system("pause");
                continue;
            }

            if (user->isAdmin()) adminMenu(dynamic_cast<Admin*>(user));
            else if (user->isDoctor()) doctorMenu(dynamic_cast<Doctor*>(user));
            else patientMenu(dynamic_cast<Patient*>(user));
        }
    }
    return 0;
}