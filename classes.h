#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <format>
#include <algorithm>

class Appointment;
class Patient;
class Person;
class Doctor;
class Admin;

class PersonManager
{
    std::map<int, Person*> people;
    int curr_id = 1;
    PersonManager();
public:
    Person* getPerson(int id);
    PersonManager(const PersonManager&) = delete;
    PersonManager(PersonManager&&) = delete;
    PersonManager& operator=(PersonManager&&) = delete;
    PersonManager& operator=(const PersonManager&) = delete;
    const std::map<int, Person*>& getPeople() const { return people; }

    Patient* createPatient(std::string _name, std::string _phone);
    Patient* createPatient(std::string _name, std::string _phone, int id);

    Doctor* createDoctor(std::string _name, std::string _phone, std::string occupation);
    Doctor* createDoctor(std::string _name, std::string _phone, std::string occupation, int id);

    Admin* createAdmin(std::string _name, std::string _phone);
    Admin* createAdmin(std::string _name, std::string _phone, int id);
    void removePerson(int id);
    static PersonManager& getInstance();
};

class Person
{
public:
    std::string name;
    std::string phone;
    int id;
    Person(std::string _name, std::string _phone, int _id);

    virtual ~Person();
    virtual void print() const;
    virtual bool isDoctor() const { return false; }
    virtual bool isAdmin() const { return false; } // <-- Admin check
};

class Patient : public Person
{
    std::vector<Appointment*> appointments;
public:
    Patient(std::string _name, std::string _phone, int _id);
    void addAppointment(Appointment* a);
    void removeAppointment(Appointment* a);
    const std::vector<Appointment*>& getAppointments() const { return appointments; }
};

class Doctor : public Person
{
    std::vector<Appointment*> appointments;
public:
    std::string occupation; // <-- Just a string now, keepin it simple
    Doctor(std::string _name, std::string _phone, std::string _occupation, int _id);
    bool isFreeOn(std::string date);
    void addAppointment(Appointment* a);
    void removeAppointment(Appointment* a);

    bool isDoctor() const override { return true; }
    std::string getOccupationName() const { return occupation; }
    const std::vector<Appointment*>& getAppointments() const { return appointments; }
};

class Admin : public Person
{
public:
    Admin(std::string _name, std::string _phone, int _id);
    bool isAdmin() const override { return true; }
};

class AppointmentManager
{
    std::map<int, Appointment*> appointments;
    int curr_id = 1;
    AppointmentManager();
public:
    const std::map<int, Appointment*>& getValues() const;
    AppointmentManager(const AppointmentManager&) = delete;
    AppointmentManager(AppointmentManager&&) = delete;
    AppointmentManager& operator=(const AppointmentManager&) = delete;
    AppointmentManager& operator=(AppointmentManager&&) = delete;

    Appointment* getAppointment(int app_id);
    Appointment* createAppointment(int p_id, int d_id, std::string time);
    Appointment* createAppointment(int id, int p_id, int d_id, std::string time); // For loading from file
    void removeAppointment(int id);

    static AppointmentManager& getInstance();
};

class Appointment
{
    std::string date;
    int patient_id;
    int doctor_id;
    int id;
public:
    Appointment(std::string _date, int _patient_id, int _doctor_id, int _id);
    std::string getDate();
    int getDoctorId() const { return doctor_id; }
    int getPatientId() const { return patient_id; }
    int getId() const { return id; }
    void print();
};