#include <cstdio>
#include <iostream>

using namespace std;

/*
    Inheritance Structure
    
    Person
        Student
            Undergraduate Student
            Graduate Student
        Faculty
            Professor
            Instructor
*/

//Person class containing a first name, last name, and age
class Person
{
    protected:
        string firstName;
        string lastName;
        int age;

    public:
        Person() {}
        Person(string fName, string lName, int x) : firstName(fName), lastName(lName), age(x) {}

        void DisplayInfo()
        {
            cout << "Name: " << firstName << ", " << lastName << '\n' << "Age: " << age << '\n';
        }
        
};

//Student class, inheriting the Person class, containing the variable grade
class Student : public Person
{
    protected:
        char grade;

    public:
        Student() {}
        Student(string fName, string lName, int x, char grd) : grade(grd)
        {
            firstName = fName;
            lastName = lName;
            age = x;
        }

        void DisplayInfo()
        {
            Person::DisplayInfo();
            cout << "Grade: " << grade << '\n';
        }
    
};

//Undergraduate Student class, inheriting the Student class, containing the variable credits
class UndergraduateStudent : public Student
{
    int credits;

    public:
        UndergraduateStudent(string fName, string lName, int x, char grd, int crd) : credits(crd)
        {
            firstName = fName;
            lastName = lName;
            age = x;
            grade = grd;
        }

        void DisplayInfo()
        {
            Student::DisplayInfo();
            cout << "Credits: " << credits << '\n';
        }
};

//Graduate Student class, inheriting the Student class, containing the variable gradYear
class GraduateStudent : public Student
{
    int gradYear;

    public:
        GraduateStudent(string fName, string lName, int x, char grd, int gy) : gradYear(gy)
        {
            firstName = fName;
            lastName = lName;
            age = x;
            grade = grd;
        }

        void DisplayInfo()
        {
            Student::DisplayInfo();
            cout << "Garduation Year: " << gradYear << '\n';
        }
};




//Faculty class, inheriting the Person class, containing the variable salary
class Faculty : public Person
{
    protected:
        int salary;

    public:
        Faculty() {}
        Faculty(string fName, string lName, int x, int sal) : salary(sal)
        {
            firstName = fName;
            lastName = lName;
            age = x;
        }

        void DisplayInfo()
        {
            Person::DisplayInfo();
            cout << "Salary: $" << salary << '\n';
        }
};

//Professor class, inheriting the Faculty class, containing the variable subject
class Professor : public Faculty
{
    string subject;

    public:
        Professor(string fName, string lName, int x, int sal, string sub) : subject(sub)
        {
            firstName = fName;
            lastName = lName;
            age = x;
            salary = sal;
        }

        void DisplayInfo()
        {
            Faculty::DisplayInfo();
            cout << "Subject: " << subject << '\n';
        }
};

//Instructor class, inheriting the Faculty class, conatining the idk variable. I didn't know what would make it different from a professor
class Instructor : public Faculty
{
    string idk;

    public:
        Instructor(string fName, string lName, int x, int sal, string str) : idk(str)
        {
            firstName = fName;
            lastName = lName;
            age = x;
            salary = sal;
        }

        void DisplayInfo()
        {
            Faculty::DisplayInfo();
            cout << "Not sure what to put here: " << idk << '\n';
        }
};



int main()
{
    Person person1("Caleb", "Sandman", 21);
    person1.DisplayInfo();

    Student student1("Caleb", "Sandman", 21, 'S');
    student1.DisplayInfo();

    Professor prof1("Dr. Edward", "Richtofen", 34, 600000, "ENC1102");
    prof1.DisplayInfo();

    return EXIT_SUCCESS;
}