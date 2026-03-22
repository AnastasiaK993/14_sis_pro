using namespace std;
#include <string>
#include <iostream>
#include <conio.h>
#include <Windows.h>//ДЛЧ ПОТОКОВ И ОСТ
#define MAX_CLIENTS 20
#define CLUB_CAPACITY 4
const wchar_t* SEMA_NAME = L"/my_semaphore";




struct ClientRecord {
    DWORD threadId; // Идентификатор потока
    DWORD arriveTick; // Время прихода посетителя  auto start = std::chrono::steady_clock::now(); tic count
    DWORD startTick; // Время начала обслуживания
    DWORD endTick; // Время завершения обслуживания
    BOOL served; // Был ли обслужен
    BOOL timeout; // Ушел ли по таймауту
};ClientRecord mass[MAX_CLIENTS];

struct ClubState {
    //ClientRecord clients[MAX_CLIENTS]; // Информация о посетителях
    LONG currentVisitors; // Текущее число занятых мест
    LONG maxVisitors; // Максимум одновременно занятых мест
    LONG servedCount; // Количество обслуженных посетителей
    LONG timeoutCount; // Количество ушедших по таймауту
}; ClubState club_smotr;

DWORD WINAPI polzovatel(LPVOID l) //поток пользователь
{
    int x = (int)l;
    HANDLE hSemaphore = OpenSemaphore(SEMAPHORE_ALL_ACCESS, FALSE, SEMA_NAME);
    DWORD Tick = GetTickCount(); //Время прихода посетителя
    mass[x].arriveTick = Tick;
    DWORD  jj=WaitForSingleObject(hSemaphore, 3000);
  
    if (jj == WAIT_OBJECT_0) {
        club_smotr.currentVisitors++;
        DWORD startTick = GetTickCount();// Время начала обслуживания
        mass[x].startTick = startTick;
    int shans = rand() % 3000 + 2000;
    Sleep(shans);
    mass[x].served = true;
    cout << " Обсулежен= " << x << endl;
    club_smotr.currentVisitors--;
     DWORD endTick = GetTickCount();
        mass[x].endTick = endTick;


        DWORD waitingTime = startTick - Tick;
        DWORD serviceTime = endTick - startTick;

        cout<< "  Ожидание=" << waitingTime << "  "  << "  Обслуживание=" << serviceTime  << endl;

 ReleaseSemaphore(hSemaphore, 1, NULL);
    }
    else {
        mass[x].timeout=true;
        
    }
   

   
    CloseHandle(hSemaphore);
    return 0;
}
 void info(){
    /* количество занятых мест
         количество обслуженных посетителей
         количество посетителей, ушедших по таймауту*/
     club_smotr.servedCount = 0;
     club_smotr.timeoutCount = 0;
 for (int i = 0;i < MAX_CLIENTS;i++)
 {
     
     if (mass[i].served) {
         club_smotr.servedCount++;
     } 
     if (mass[i].timeout) {
         club_smotr.timeoutCount++;
     }

 }
 cout << "Текущее число занятых мест="<< club_smotr.currentVisitors <<endl;
 cout << "Количество обслуженных посетителей="<< club_smotr.servedCount <<endl;
 cout << "количество посетителей, ушедших по таймауту="<< club_smotr.timeoutCount <<endl;
}
DWORD WINAPI Caretaker(LPVOID l) //поток наблюдатель
{
 int x = (int)l;
    HANDLE hSemaphore = OpenSemaphore(SEMAPHORE_ALL_ACCESS, FALSE, SEMA_NAME); 
    DWORD  jj = WaitForSingleObject(hSemaphore, INFINITE);
    if (jj == WAIT_OBJECT_0) {
 while ((club_smotr.servedCount+ club_smotr.timeoutCount)!= MAX_CLIENTS)
    {
        Sleep(500);
        info();
    }
 ReleaseSemaphore(hSemaphore, 1, NULL);
    }
   
    cout << "Конец программы" << endl;
    CloseHandle(hSemaphore);
    return 0;
}


int main()
{
    setlocale(0, "rus");
    CreateSemaphore(NULL, CLUB_CAPACITY + 1, CLUB_CAPACITY + 1, SEMA_NAME);
    HANDLE handle;
    DWORD chtoto;
    handle = CreateThread(NULL, 0, Caretaker, (void*)12, 0, &chtoto);
    SetThreadPriority(handle, THREAD_PRIORITY_LOWEST);

    HANDLE whatever[MAX_CLIENTS];
    DWORD memorywhere[MAX_CLIENTS];
    for (int i = 0;i < MAX_CLIENTS;i++)
    {
        whatever[i] = CreateThread(NULL, 0, polzovatel, (void*)i, 0, &memorywhere[i]);  cout << "пользователь " << i << " создался" << endl;
     mass[i].threadId= memorywhere[i];
 
    if (i>10)
    {
        SetThreadPriority(whatever[i], THREAD_PRIORITY_NORMAL);
    }
    else {
        if (i>5)
        {
            SetThreadPriority(whatever[i], THREAD_PRIORITY_BELOW_NORMAL);
        }
        else
        {
            SetThreadPriority(whatever[i], THREAD_PRIORITY_HIGHEST);

        }
    }
    }


  


   

    WaitForSingleObject(handle,INFINITE);
    WaitForMultipleObjects(MAX_CLIENTS, whatever, true, INFINITE);//все пользователи 
    for (int i = 0;i < MAX_CLIENTS;i++)
    {
        CloseHandle(whatever[i]);
    } CloseHandle(handle);
    return 0;
}
