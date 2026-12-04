#include <iostream>

// 在这里定义 ISpeaker
class ISpeaker {
public:
    virtual void talk() const= 0;
    virtual ~ISpeaker() = default;
};
// 在这里定义 Student
class Student : public ISpeaker {
public:
    Student() = default;
    void talk() const override{
        std::cout << "is student" << std::endl;
    }
};
// 在这里定义 Teacher
class Teacher : public ISpeaker {
public:
    Teacher() = default;
    void talk() const override{
        std::cout <<"is teacher" << std::endl; 
    }
};

int main() {
    Student student;
    student.talk();

    ISpeaker* p = new Teacher();
    p->talk();
    delete p;

    return 0;
}