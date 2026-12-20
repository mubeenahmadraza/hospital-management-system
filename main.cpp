#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

int getNumber(string message)
{
    int number;
    cout << message;
    cin >> number;
    cin.ignore(1000, '\n');
    return number;
}

string getText(string message)
{
    string text;
    cout << message;
    getline(cin, text);
    return text;
}

class Person
{
private:
    string name;
    int age;
    string gender;
    string contact;

public:
    Person()
    {
        name = "Unknown";
        age = 0;
        gender = "Not Set";
        contact = "Not Set";
    }

    void setPersonData()
    {
        name = getText("Enter Name: ");
        age = getNumber("Enter Age: ");
        gender = getText("Enter Gender: ");
        contact = getText("Enter Contact Number: ");
    }

    void displayPersonData()
    {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Gender: " << gender << endl;
        cout << "Contact Number: " << contact << endl;
    }

    virtual void display() = 0;

    virtual ~Person()
    {
    }
};

class Patient : public Person
{
private:
    int patientID;
    string disease;
    string address;

public:
    Patient()
    {
        patientID = 0;
        disease = "Not Set";
        address = "Not Set";
    }

    void addPatient(int id)
    {
        patientID = id;
        setPersonData();
        disease = getText("Enter Disease: ");
        address = getText("Enter Address: ");
    }

    void updatePatient()
    {
        cout << "Enter New Patient Information\n";
        setPersonData();
        disease = getText("Enter Disease: ");
        address = getText("Enter Address: ");
    }

    int getPatientID()
    {
        return patientID;
    }

    void displayPatient()
    {
        cout << "Patient ID: " << patientID << endl;
        displayPersonData();
        cout << "Disease: " << disease << endl;
        cout << "Address: " << address << endl;
    }

    void display()
    {
        displayPatient();
    }
};

class Doctor : public Person
{
private:
    int doctorID;
    string specialization;
    string availability;

public:
    Doctor()
    {
        doctorID = 0;
        specialization = "Not Set";
        availability = "Not Set";
    }

    void addDoctor(int id)
    {
        doctorID = id;
        setPersonData();
        specialization = getText("Enter Specialization: ");
        availability = getText("Enter Availability: ");
    }

    void updateDoctor()
    {
        cout << "Enter New Doctor Information\n";
        setPersonData();
        specialization = getText("Enter Specialization: ");
        availability = getText("Enter Availability: ");
    }

    int getDoctorID()
    {
        return doctorID;
    }

    void displayDoctor()
    {
        cout << "Doctor ID: " << doctorID << endl;
        displayPersonData();
        cout << "Specialization: " << specialization << endl;
        cout << "Availability: " << availability << endl;
    }

    void display()
    {
        displayDoctor();
    }
};

class Appointment
{
private:
    int appointmentID;
    int patientID;
    int doctorID;
    string date;
    string time;

public:
    Appointment()
    {
        appointmentID = 0;
        patientID = 0;
        doctorID = 0;
    }

    void createAppointment(int aID, int pID, int dID)
    {
        appointmentID = aID;
        patientID = pID;
        doctorID = dID;
        date = getText("Enter Appointment Date: ");
        time = getText("Enter Appointment Time: ");
    }

    int getAppointmentID()
    {
        return appointmentID;
    }

    int getPatientID()
    {
        return patientID;
    }

    int getDoctorID()
    {
        return doctorID;
    }

    void displayAppointment()
    {
        cout << "Appointment ID: " << appointmentID << endl;
        cout << "Patient ID: " << patientID << endl;
        cout << "Doctor ID: " << doctorID << endl;
        cout << "Date: " << date << endl;
        cout << "Time: " << time << endl;
    }
};

class Hospital
{
private:
    Patient patients[MAX];
    Doctor doctors[MAX];
    Appointment appointments[MAX];
    int patientCount;
    int doctorCount;
    int appointmentCount;
    int nextPatientID;
    int nextDoctorID;
    int nextAppointmentID;

    int findPatient(int id)
    {
        for (int i = 0; i < patientCount; i++)
        {
            if (patients[i].getPatientID() == id)
                return i;
        }
        return -1;
    }

    int findDoctor(int id)
    {
        for (int i = 0; i < doctorCount; i++)
        {
            if (doctors[i].getDoctorID() == id)
                return i;
        }
        return -1;
    }

    int findAppointment(int id)
    {
        for (int i = 0; i < appointmentCount; i++)
        {
            if (appointments[i].getAppointmentID() == id)
                return i;
        }
        return -1;
    }

public:
    Hospital()
    {
        patientCount = 0;
        doctorCount = 0;
        appointmentCount = 0;
        nextPatientID = 1;
        nextDoctorID = 1;
        nextAppointmentID = 1;
        cout << "Hospital Management System Started\n";
    }

    ~Hospital()
    {
        cout << "Hospital Management System Closed\n";
    }

    void addPatient()
    {
        if (patientCount == MAX)
        {
            cout << "Patient List is Full\n";
            return;
        }

        cout << "\n--- Add Patient ---\n";
        patients[patientCount].addPatient(nextPatientID);
        cout << "Patient Added. Patient ID: " << nextPatientID << endl;
        patientCount++;
        nextPatientID++;
    }

    void searchPatient()
    {
        int id = getNumber("Enter Patient ID: ");
        int index = findPatient(id);

        if (index == -1)
            cout << "Patient Not Found\n";
        else
        {
            Person *p = &patients[index];
            p->display();
        }
    }

    void updatePatient()
    {
        int id = getNumber("Enter Patient ID to Update: ");
        int index = findPatient(id);

        if (index == -1)
            cout << "Patient Not Found\n";
        else
        {
            patients[index].updatePatient();
            cout << "Patient Updated Successfully\n";
        }
    }

    void deletePatient()
    {
        int id = getNumber("Enter Patient ID to Delete: ");
        int index = findPatient(id);

        if (index == -1)
        {
            cout << "Patient Not Found\n";
            return;
        }

        for (int i = 0; i < appointmentCount; i++)
        {
            if (appointments[i].getPatientID() == id)
            {
                cout << "Cancel the patient's appointment first.\n";
                return;
            }
        }

        for (int i = index; i < patientCount - 1; i++)
            patients[i] = patients[i + 1];

        patientCount--;
        cout << "Patient Deleted Successfully\n";
    }

    void displayPatients()
    {
        if (patientCount == 0)
        {
            cout << "No Patient Records\n";
            return;
        }

        for (int i = 0; i < patientCount; i++)
        {
            cout << "\n--------------------\n";
            Person *p = &patients[i];
            p->display();
        }
    }

    void addDoctor()
    {
        if (doctorCount == MAX)
        {
            cout << "Doctor List is Full\n";
            return;
        }

        cout << "\n--- Add Doctor ---\n";
        doctors[doctorCount].addDoctor(nextDoctorID);
        cout << "Doctor Added. Doctor ID: " << nextDoctorID << endl;
        doctorCount++;
        nextDoctorID++;
    }

    void searchDoctor()
    {
        int id = getNumber("Enter Doctor ID: ");
        int index = findDoctor(id);

        if (index == -1)
            cout << "Doctor Not Found\n";
        else
        {
            Person *p = &doctors[index];
            p->display();
        }
    }

    void updateDoctor()
    {
        int id = getNumber("Enter Doctor ID to Update: ");
        int index = findDoctor(id);

        if (index == -1)
            cout << "Doctor Not Found\n";
        else
        {
            doctors[index].updateDoctor();
            cout << "Doctor Updated Successfully\n";
        }
    }

    void deleteDoctor()
    {
        int id = getNumber("Enter Doctor ID to Delete: ");
        int index = findDoctor(id);

        if (index == -1)
        {
            cout << "Doctor Not Found\n";
            return;
        }

        for (int i = 0; i < appointmentCount; i++)
        {
            if (appointments[i].getDoctorID() == id)
            {
                cout << "Cancel the doctor's appointment first.\n";
                return;
            }
        }

        for (int i = index; i < doctorCount - 1; i++)
            doctors[i] = doctors[i + 1];

        doctorCount--;
        cout << "Doctor Deleted Successfully\n";
    }

    void displayDoctors()
    {
        if (doctorCount == 0)
        {
            cout << "No Doctor Records\n";
            return;
        }

        for (int i = 0; i < doctorCount; i++)
        {
            cout << "\n--------------------\n";
            Person *p = &doctors[i];
            p->display();
        }
    }

    void createAppointment()
    {
        if (appointmentCount == MAX)
        {
            cout << "Appointment List is Full\n";
            return;
        }

        if (patientCount == 0 || doctorCount == 0)
        {
            cout << "Add a patient and a doctor first.\n";
            return;
        }

        int pID = getNumber("Enter Patient ID: ");
        if (findPatient(pID) == -1)
        {
            cout << "Patient ID Does Not Exist\n";
            return;
        }

        int dID = getNumber("Enter Doctor ID: ");
        if (findDoctor(dID) == -1)
        {
            cout << "Doctor ID Does Not Exist\n";
            return;
        }

        appointments[appointmentCount].createAppointment(nextAppointmentID, pID, dID);
        cout << "Appointment Created. Appointment ID: " << nextAppointmentID << endl;
        appointmentCount++;
        nextAppointmentID++;
    }

    void searchAppointment()
    {
        int id = getNumber("Enter Appointment ID: ");
        int index = findAppointment(id);

        if (index == -1)
            cout << "Appointment Not Found\n";
        else
            appointments[index].displayAppointment();
    }

    void cancelAppointment()
    {
        int id = getNumber("Enter Appointment ID to Cancel: ");
        int index = findAppointment(id);

        if (index == -1)
        {
            cout << "Appointment Not Found\n";
            return;
        }

        for (int i = index; i < appointmentCount - 1; i++)
            appointments[i] = appointments[i + 1];

        appointmentCount--;
        cout << "Appointment Cancelled Successfully\n";
    }

    void displayAppointments()
    {
        if (appointmentCount == 0)
        {
            cout << "No Appointment Records\n";
            return;
        }

        for (int i = 0; i < appointmentCount; i++)
        {
            cout << "\n--------------------\n";
            appointments[i].displayAppointment();
        }
    }

    void displayRecords()
    {
        int choice;
        do
        {
            cout << "\n--- DISPLAY RECORDS ---\n";
            cout << "1. Patients\n";
            cout << "2. Doctors\n";
            cout << "3. Appointments\n";
            cout << "4. All Records\n";
            cout << "0. Back\n";
            choice = getNumber("Enter Choice: ");

            switch (choice)
            {
                case 1: displayPatients(); break;
                case 2: displayDoctors(); break;
                case 3: displayAppointments(); break;
                case 4:
                    displayPatients();
                    displayDoctors();
                    displayAppointments();
                    break;
                case 0: break;
                default: cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }

    void patientMenu()
    {
        int choice;
        do
        {
            cout << "\n--- PATIENT MANAGEMENT ---\n";
            cout << "1. Add Patient\n2. Search Patient\n3. Update Patient\n";
            cout << "4. Delete Patient\n5. Display Patients\n0. Back\n";
            choice = getNumber("Enter Choice: ");

            switch (choice)
            {
                case 1: addPatient(); break;
                case 2: searchPatient(); break;
                case 3: updatePatient(); break;
                case 4: deletePatient(); break;
                case 5: displayPatients(); break;
                case 0: break;
                default: cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }

    void doctorMenu()
    {
        int choice;
        do
        {
            cout << "\n--- DOCTOR MANAGEMENT ---\n";
            cout << "1. Add Doctor\n2. Search Doctor\n3. Update Doctor\n";
            cout << "4. Delete Doctor\n5. Display Doctors\n0. Back\n";
            choice = getNumber("Enter Choice: ");

            switch (choice)
            {
                case 1: addDoctor(); break;
                case 2: searchDoctor(); break;
                case 3: updateDoctor(); break;
                case 4: deleteDoctor(); break;
                case 5: displayDoctors(); break;
                case 0: break;
                default: cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }

    void appointmentMenu()
    {
        int choice;
        do
        {
            cout << "\n--- APPOINTMENT MANAGEMENT ---\n";
            cout << "1. Create Appointment\n2. Search Appointment\n";
            cout << "3. Cancel Appointment\n4. Display Appointments\n0. Back\n";
            choice = getNumber("Enter Choice: ");

            switch (choice)
            {
                case 1: createAppointment(); break;
                case 2: searchAppointment(); break;
                case 3: cancelAppointment(); break;
                case 4: displayAppointments(); break;
                case 0: break;
                default: cout << "Invalid Choice\n";
            }
        } while (choice != 0);
    }
};

int main()
{
    Hospital hospital;
    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "     HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "=================================\n";
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Appointment Management\n";
        cout << "4. Display Records\n";
        cout << "0. Exit\n";
        choice = getNumber("Enter Your Choice: ");

        switch (choice)
        {
            case 1: hospital.patientMenu(); break;
            case 2: hospital.doctorMenu(); break;
            case 3: hospital.appointmentMenu(); break;
            case 4: hospital.displayRecords(); break;
            case 0: cout << "Thank You\n"; break;
            default: cout << "Invalid Choice\n";
        }
    } while (choice != 0);

    return 0;
}