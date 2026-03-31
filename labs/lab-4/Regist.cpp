#include "Regist.h"

using namespace std;

Registration::Registration() : studentId(0), semester(0), count(0)
{
}

long Registration::GetStudentId() const
{
    return studentId;
}

int Registration::GetSemester() const
{
    return semester;
}

int Registration::GetCredits() const
{
    int sum = 0;
    for (int i = 0; i < count; i++)
        sum += results[i].GetCredits();

    return sum;
}

int Registration::GetCount() const
{
    return count;
}

const Result& Registration::GetResult(int index) const
{
    return results[index];
}

void Registration::SetStudentId(long id)
{
    studentId = id;
}

void Registration::SetSemester(int semester)
{
    this->semester = semester;
}

void Registration::SetCount(int count)
{
    this->count = count;
}

void Registration::SetResult(int index, const Result& r)
{
    results[index] = r;
}


ostream& operator<<(ostream& os, const Registration& r)
{
    os << "Student ID: " << r.GetStudentId() << '\n'
       << "Semester:  " << r.GetSemester() << '\n';

    for (int i = 0; i < r.GetCount(); i++)
        os << r.GetResult(i);

    return os;
}

istream& operator>>(istream& input, Registration& r)
{
    long studentId;
    int semester, count;
    input >> studentId >> semester >> count;

    r.SetStudentId(studentId);
    r.SetSemester(semester);
    r.SetCount(count);

    for (int i = 0; i < count; i++)
    {
        Result res;
        input >> res;
        r.SetResult(i, res);
    }

    return input;
}
