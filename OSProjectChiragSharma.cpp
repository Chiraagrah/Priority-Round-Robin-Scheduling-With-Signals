#include <iostream>
#include <string>
#include <variant>
int GlobalTick = 0;
int IDCounter = 1;
int signalCount[1000] = {0};
std::string GanttChart[1000] = {""};
int GanttChartEntryCount = 0;
int ProcessEndTime[1000] = {0};
int ProcessEndTimeCount = 1;
class Process
{
public:
    int ID;
    int BurstTime;
    int RunTime = 0;
    int Priority;
    Process() {};
    Process(int id, int priority)
    {
        ID = id;
        if (priority == 1)
            BurstTime = 5;
        else if (priority == 2)
            BurstTime = 10;
        else if (priority == 3)
            BurstTime = 7;
        Priority = priority;
    }
    void Run();
};
class ReadyQueue
{
public:
    Process ReadyQueueA[100];
    Process ReadyQueueB[100];
    Process ReadyQueueC[100];
    int posA = 0;
    int posB = 0;
    int posC = 0;
    void enqueue(Process p)
    {
        if (p.Priority == 1)
        {
            ReadyQueueC[posC++] = p;
        }
        else if (p.Priority == 2)
        {
            ReadyQueueA[posA++] = p;
        }
        else if (p.Priority == 3)
        {
            ReadyQueueB[posB++] = p;
        }
    }
    void enqueueBeg(Process p)
    {
        if (p.Priority == 1)
        {
            for (int i = posC; i > 0; i--)
            {
                ReadyQueueC[i] = ReadyQueueC[i - 1];
            }
            ReadyQueueC[0] = p;
            posC++;
        }
        else if (p.Priority == 2)
        {
            for (int i = posA; i > 0; i--)
            {
                ReadyQueueA[i] = ReadyQueueA[i - 1];
            }
            ReadyQueueA[0] = p;
            posA++;
        }
        else if (p.Priority == 3)
        {
            for (int i = posB; i > 0; i--)
            {
                ReadyQueueB[i] = ReadyQueueB[i - 1];
            }
            ReadyQueueB[0] = p;
            posB++;
        }
    }
    Process dequeue()
    {
        if (posC > 0)
        {
            Process value = ReadyQueueC[0];
            for (int i = 0; i < posC - 1; i++)
            {
                ReadyQueueC[i] = ReadyQueueC[i + 1];
            }
            posC--;
            return value;
        }
        else if (posA > 0)
        {
            Process value = ReadyQueueA[0];
            for (int i = 0; i < posA - 1; i++)
            {
                ReadyQueueA[i] = ReadyQueueA[i + 1];
            }
            posA--;
            return value;
        }
        else if (posB > 0)
        {
            Process value = ReadyQueueB[0];
            for (int i = 0; i < posB - 1; i++)
            {
                ReadyQueueB[i] = ReadyQueueB[i + 1];
            }
            posB--;
            return value;
        }
        return Process(0, 1);
    }
};
ReadyQueue RQ;
void Process::Run()
{
    RunTime++;
    if (RunTime % 3 == 0 && RunTime <= BurstTime && Priority == 2)
    {
        RQ.enqueue(Process(IDCounter++, 3));
    }
    else if (RunTime % 3 == 0 && RunTime <= BurstTime && Priority == 3)
    {
        RQ.enqueue(Process(IDCounter++, 1));
    }
}
void RoundRobin(int TimeQuantum)
{
    while (RQ.posA != 0 || RQ.posB != 0 || RQ.posC != 0)
    {
        Process proc = RQ.dequeue();
        bool finished_early = false;
        for (int i = 0; i < TimeQuantum; i++)
        {
            proc.Run();
            if (GlobalTick > 0 && GlobalTick % 3 == 0)
            {
                signalCount[proc.ID] += 1;
            }
            GlobalTick++;
            if (proc.RunTime == proc.BurstTime)
            {
                finished_early = true;
                GanttChart[GanttChartEntryCount++] = "P" + std::to_string(proc.ID);
                ProcessEndTime[ProcessEndTimeCount++] = GlobalTick;
                break;
            }
        }
        if (!finished_early)
        {
            GanttChart[GanttChartEntryCount++] = "P" + std::to_string(proc.ID);
            ProcessEndTime[ProcessEndTimeCount++] = GlobalTick;
            RQ.enqueueBeg(proc);
        }
    }
    std::cout << "\nRound Robin Completed." << std::endl;
}
void PrintGanttChart()
{
    for (int i = 0; i < GanttChartEntryCount * 5; i++)
    {
        if (i % 5 == 0)
        {
            std::cout << '+';
        }
        else
        {
            std::cout << '-';
        }
    }
    std::cout << '+' << std::endl;
    std::cout << "|";
    for (int i = 0; i < GanttChartEntryCount; i++)
    {
        if (GanttChart[i].length() == 2)
        {
            std::cout << " " << GanttChart[i] << " |";
        }
        else
        {
            std::cout << " " << GanttChart[i] << "|";
        }
    }
    std::cout << std::endl;
    for (int i = 0; i < GanttChartEntryCount * 5; i++)
    {
        if (i % 5 == 0)
        {
            std::cout << '+';
        }
        else
        {
            std::cout << '-';
        }
    }
    std::cout << '+' << std::endl;
    for (int i = 0; i < ProcessEndTimeCount; i++)
    {
        if (i == 0)
        {
            std::cout << ProcessEndTime[i];
        }
        else
        {
            if (ProcessEndTime[i] < 10)
            {
                std::cout << "    " << ProcessEndTime[i];
            }
            else
            {
                std::cout << "   " << ProcessEndTime[i];
            }
        }
    }
}

int main()
{
    RQ.enqueue(Process(IDCounter++, 2));
    RQ.enqueue(Process(IDCounter++, 3));
    RoundRobin(4);
    std::cout << "\n--- Gantt Chart ---" << std::endl;
    PrintGanttChart();
    std::cout << "\nSignals Received by Each Processes:\n";
    for (int i = 1; i < IDCounter; i++)
    {
        std::cout << "Signal Counts for P" << i << " -> " << signalCount[i] << std::endl;
    }
}