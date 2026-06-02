#include "classes.h"

PersonManager::PersonManager() {}

Person* PersonManager::getPerson(int id) { return people.count(id) ? people[id] : nullptr; }

Patient* PersonManager::createPatient(std::string _name, std::string _phone) {
    Patient* p = new Patient(_name, _phone, curr_id);
    people[curr_id] = p;
    curr_id++;
    return p;
}

Patient* PersonManager::createPatient(std::string _name, std::string _phone, int id) {
    Patient* p = new Patient(_name, _phone, id);
    people[id] = p;
    if (id >= curr_id) { curr_id = id + 1; };
    return p;
}

Doctor* PersonManager::createDoctor(std::string _name, std::string _phone, std::string oc) {
    Doctor* d = new Doctor(_name, _phone, oc, curr_id);
    people[curr_id] = d;
    curr_id++;
    return d;
}

Doctor* PersonManager::createDoctor(std::string _name, std::string _phone, std::string oc, int id) {
    Doctor* d = new Doctor(_name, _phone, oc, id);
    people[id] = d;
    if (id >= curr_id) { curr_id = id + 1; };
    return d;
}

Admin* PersonManager::createAdmin(std::string _name, std::string _phone) {
    Admin* a = new Admin(_name, _phone, curr_id);
    people[curr_id] = a;
    curr_id++;
    return a;
}

Admin* PersonManager::createAdmin(std::string _name, std::string _phone, int id) {
    Admin* a = new Admin(_name, _phone, id);
    people[id] = a;
    if (id >= curr_id) { curr_id = id + 1; };
    return a;
}

PersonManager& PersonManager::getInstance() {
    static PersonManager instance;
    return instance;
}

void PersonManager::removePerson(int id) {
    auto it = people.find(id);
    if (it != people.end()) {
        delete it->second;
        people.erase(it);
    }
}

Person::Person(std::string _name, std::string _phone, int _id) : name(_name), phone(_phone), id(_id) {}
Person::~Person() {}
void Person::print() const { std::cout << "Ім'я: " << name << " Телефон: " << phone << std::endl; }

Patient::Patient(std::string _name, std::string _phone, int _id) : Person(_name, _phone, _id) {}
void Patient::addAppointment(Appointment* a) { appointments.push_back(a); }
void Patient::removeAppointment(Appointment* a) {
    appointments.erase(std::remove(appointments.begin(), appointments.end(), a), appointments.end());
}

Doctor::Doctor(std::string _name, std::string _phone, std::string _occupation, int _id) : Person(_name, _phone, _id), occupation(_occupation) {}
void Doctor::addAppointment(Appointment* a) { appointments.push_back(a); }
void Doctor::removeAppointment(Appointment* a) {
    appointments.erase(std::remove(appointments.begin(), appointments.end(), a), appointments.end());
}
bool Doctor::isFreeOn(std::string date) {
    for (auto app : appointments) {
        if (app->getDate() == date) return false;
    }
    return true;
}

Admin::Admin(std::string _name, std::string _phone, int _id) : Person(_name, _phone, _id) {}

Appointment::Appointment(std::string _date, int _patient_id, int _doctor_id, int _id) : date(_date), patient_id(_patient_id), doctor_id(_doctor_id), id(_id) {}
void Appointment::print() {
    PersonManager& pm = PersonManager::getInstance();
    std::cout << "Дата: " << date << " Лікар " << pm.getPerson(doctor_id)->name << " | Пацієнт " << pm.getPerson(patient_id)->name << std::endl;
}
std::string Appointment::getDate() { return date; }

AppointmentManager::AppointmentManager() {}

Appointment* AppointmentManager::createAppointment(int p_id, int d_id, std::string time) {
    Appointment* app = new Appointment(time, p_id, d_id, curr_id);
    PersonManager& pm = PersonManager::getInstance();
    dynamic_cast<Patient*>(pm.getPerson(p_id))->addAppointment(app);
    dynamic_cast<Doctor*>(pm.getPerson(d_id))->addAppointment(app);
    appointments[curr_id] = app;
    curr_id++;
    return app;
}

Appointment* AppointmentManager::createAppointment(int id, int p_id, int d_id, std::string time) {
    Appointment* app = new Appointment(time, p_id, d_id, id);
    PersonManager& pm = PersonManager::getInstance();
    dynamic_cast<Patient*>(pm.getPerson(p_id))->addAppointment(app);
    dynamic_cast<Doctor*>(pm.getPerson(d_id))->addAppointment(app);
    appointments[id] = app;
    if (id >= curr_id) { curr_id = id + 1; }
    return app;
}

void AppointmentManager::removeAppointment(int id) {
    auto it = appointments.find(id);
    if (it != appointments.end()) {
        delete it->second;
        appointments.erase(it);
    }
}

AppointmentManager& AppointmentManager::getInstance() {
    static AppointmentManager instance;
    return instance;
}
Appointment* AppointmentManager::getAppointment(int id) { return appointments[id]; }
const std::map<int, Appointment*>& AppointmentManager::getValues() const { return appointments; }