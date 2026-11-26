
#include <stdio.h>
#include <windows.h>

#define MAX_STUDENTS 100

// 학생 정보 구조체
typedef struct
{
    int id;
    char name[30];
    float korean;
    float english;
    float math;
} Student;

// 전역 변수
Student students[MAX_STUDENTS];
int studentCount = 0;

// 함수 선언
void showMenu(void);
void registerStudent(void);
void showStudents(void);
void searchStudent(void);
void showStatistics(void);
void clearInput(void);
float calculateAverage(Student s);
char calculateGrade(float average);

// 입력 버퍼 비우기
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// 학생 평균 계산
float calculateAverage(Student s)
{
    return (s.korean + s.english + s.math) / 3.0f;
}

// 학점 계산
char calculateGrade(float average)
{
    if (average >= 90)
        return 'A';
    else if (average >= 80)
        return 'B';
    else if (average >= 70)
        return 'C';
    else if (average >= 60)
        return 'D';
    else
        return 'F';
}

// 메뉴 출력
void showMenu(void)
{
    printf("\n====================================\n");
    printf("       학생 성적 관리 프로그램\n");
    printf("====================================\n");
    printf("1. 학생 등록\n");
    printf("2. 전체 학생 조회\n");
    printf("3. 학생 검색\n");
    printf("4. 성적 통계\n");
    printf("5. 프로그램 종료\n");
    printf("====================================\n");
}

// 학생 등록
void registerStudent(void)
{
    Student newStudent;

    if (studentCount >= MAX_STUDENTS)
    {
        printf("\n학생 등록 공간이 가득 찼습니다.\n");
        return;
    }

    printf("\n[학생 등록]\n");

    printf("학번 입력: ");
    if (scanf_s("%d", &newStudent.id) != 1)
    {
        printf("잘못된 입력입니다.\n");
        clearInput();
        return;
    }
    clearInput();

    // 학번 중복 확인
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == newStudent.id)
        {
            printf("이미 등록된 학번입니다.\n");
            return;
        }
    }

    printf("이름 입력: ");
    if (scanf_s("%29s", newStudent.name,
        (unsigned)sizeof(newStudent.name)) != 1)
    {
        printf("이름 입력에 실패했습니다.\n");
        clearInput();
        return;
    }
    clearInput();

    printf("국어 점수 입력: ");
    if (scanf_s("%f", &newStudent.korean) != 1)
    {
        printf("잘못된 점수입니다.\n");
        clearInput();
        return;
    }
    clearInput();

    printf("영어 점수 입력: ");
    if (scanf_s("%f", &newStudent.english) != 1)
    {
        printf("잘못된 점수입니다.\n");
        clearInput();
        return;
    }
    clearInput();

    printf("수학 점수 입력: ");
    if (scanf_s("%f", &newStudent.math) != 1)
    {
        printf("잘못된 점수입니다.\n");
        clearInput();
        return;
    }
    clearInput();

    if (newStudent.korean < 0 || newStudent.korean > 100 ||
        newStudent.english < 0 || newStudent.english > 100 ||
        newStudent.math < 0 || newStudent.math > 100)
    {
        printf("점수는 0점부터 100점까지만 입력할 수 있습니다.\n");
        return;
    }

    students[studentCount] = newStudent;
    studentCount++;

    printf("\n학생 등록이 완료되었습니다.\n");
}

// 전체 학생 조회
void showStudents(void)
{
    printf("\n[전체 학생 조회]\n");

    if (studentCount == 0)
    {
        printf("등록된 학생이 없습니다.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        float average = calculateAverage(students[i]);

        printf("\n----------------------------\n");
        printf("학번: %d\n", students[i].id);
        printf("이름: %s\n", students[i].name);
        printf("국어: %.1f\n", students[i].korean);
        printf("영어: %.1f\n", students[i].english);
        printf("수학: %.1f\n", students[i].math);
        printf("평균: %.2f\n", average);
        printf("학점: %c\n", calculateGrade(average));
    }

    printf("\n총 학생 수: %d명\n", studentCount);
}

// 학생 검색
void searchStudent(void)
{
    int searchId;
    int found = 0;

    printf("\n[학생 검색]\n");
    printf("검색할 학번 입력: ");

    if (scanf_s("%d", &searchId) != 1)
    {
        printf("잘못된 입력입니다.\n");
        clearInput();
        return;
    }
    clearInput();

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == searchId)
        {
            float average = calculateAverage(students[i]);

            printf("\n학생을 찾았습니다.\n");
            printf("학번: %d\n", students[i].id);
            printf("이름: %s\n", students[i].name);
            printf("평균: %.2f\n", average);
            printf("학점: %c\n", calculateGrade(average));

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("해당 학번의 학생이 없습니다.\n");
    }
}

// 성적 통계
void showStatistics(void)
{
    float koreanTotal = 0;
    float englishTotal = 0;
    float mathTotal = 0;

    printf("\n[성적 통계]\n");

    if (studentCount == 0)
    {
        printf("등록된 학생이 없습니다.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        koreanTotal += students[i].korean;
        englishTotal += students[i].english;
        mathTotal += students[i].math;
    }

    printf("등록 학생 수: %d명\n", studentCount);
    printf("국어 평균: %.2f점\n", koreanTotal / studentCount);
    printf("영어 평균: %.2f점\n", englishTotal / studentCount);
    printf("수학 평균: %.2f점\n", mathTotal / studentCount);
}

// 메인 함수
int main(void)
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int choice;

    while (1)
    {
        showMenu();

        printf("메뉴 선택: ");

        if (scanf_s("%d", &choice) != 1)
        {
            printf("숫자를 입력해 주세요.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice)
        {
        case 1:
            registerStudent();
            break;

        case 2:
            showStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            showStatistics();
            break;

        case 5:
            printf("\n프로그램을 종료합니다.\n");
            return 0;

        default:
            printf("잘못된 메뉴 번호입니다.\n");
            break;
        }
    }
}
