#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

enum class TrainType { EXPRESS, PASSENGER, FREIGHT, LOCAL };

struct Train {
    string trainId;
    string trainName;
    TrainType type;
    string source;
    string destination;
    string scheduledArrival;
    string scheduledDeparture;
    int duration;
    int priority;

    Train() {}

    Train(string id, string name, TrainType t, string src, string dst,
          string arrival, string departure, int dur)
    {
        trainId = id;
        trainName = name;
        type = t;
        source = src;
        destination = dst;
        scheduledArrival = arrival;
        scheduledDeparture = departure;
        duration = dur;

        switch (t)
        {
        case TrainType::EXPRESS:
            priority = 1;
            break;
        case TrainType::PASSENGER:
            priority = 2;
            break;
        case TrainType::LOCAL:
            priority = 3;
            break;
        case TrainType::FREIGHT:
            priority = 4;
            break;
        }
    }
};

struct Platform {
    int platformNo;
    bool isOccupied;
    Train currentTrain;
    string occupiedFrom;
    string occupiedTill;

    vector<pair<Train, string> > history;

    Platform()
    {
        platformNo = 0;
        isOccupied = false;
    }

    Platform(int no)
    {
        platformNo = no;
        isOccupied = false;
    }
};

struct TrainComparator {
    bool operator()(const Train& a, const Train& b)
    {
        return a.priority > b.priority;
    }
};

class TrainPlatformSystem {
private:
    int totalPlatforms;
    map<int, Platform> platforms;

    priority_queue<
        Train,
        vector<Train>,
        TrainComparator
    > waitingQueue;

    int allocatedCount;
    int waitlistedCount;

public:
    TrainPlatformSystem(int n)
    {
        totalPlatforms = n;
        allocatedCount = 0;
        waitlistedCount = 0;

        for (int i = 1; i <= n; i++)
        {
            platforms[i] = Platform(i);
        }

        cout << "[SYSTEM] Initialized with "
             << n
             << " platforms.\n";
    }

    int findFreePlatform()
    {
        map<int, Platform>::iterator it;

        for (it = platforms.begin(); it != platforms.end(); ++it)
        {
            if (!it->second.isOccupied)
            {
                return it->first;
            }
        }

        return -1;
    }

    bool allocatePlatform(Train& train)
    {
        int platNo = findFreePlatform();

        if (platNo == -1)
        {
            waitingQueue.push(train);
            waitlistedCount++;

            cout << "[WAITLIST] Train "
                 << train.trainId
                 << " added to waiting queue.\n";

            return false;
        }

        Platform& plat = platforms[platNo];

        plat.isOccupied = true;
        plat.currentTrain = train;
        plat.occupiedFrom = train.scheduledArrival;
        plat.occupiedTill = train.scheduledDeparture;

        plat.history.push_back(
            make_pair(train, train.scheduledArrival)
        );

        allocatedCount++;

        cout << "[ALLOCATED] Train "
             << train.trainId
             << " -> Platform "
             << platNo
             << endl;

        return true;
    }

    void freePlatform(int platNo)
    {
        if (platforms.find(platNo) == platforms.end())
        {
            cout << "Platform not found.\n";
            return;
        }

        Platform& plat = platforms[platNo];

        if (!plat.isOccupied)
        {
            cout << "Platform already free.\n";
            return;
        }

        cout << "[DEPARTED] "
             << plat.currentTrain.trainId
             << endl;

        plat.isOccupied = false;

        if (!waitingQueue.empty())
        {
            Train next = waitingQueue.top();
            waitingQueue.pop();

            waitlistedCount--;

            plat.isOccupied = true;
            plat.currentTrain = next;

            plat.history.push_back(
                make_pair(next, next.scheduledArrival)
            );

            allocatedCount++;

            cout << "[QUEUE->PLATFORM] "
                 << next.trainId
                 << " assigned to Platform "
                 << platNo
                 << endl;
        }
    }

    void displayStatus() const
    {
        cout << "\n=============================\n";
        cout << "TRAIN PLATFORM STATUS BOARD\n";
        cout << "=============================\n";

        cout << left
             << setw(10) << "Platform"
             << setw(12) << "Status"
             << setw(15) << "Train ID"
             << setw(20) << "Train Name"
             << endl;

        map<int, Platform>::const_iterator it;

        for (it = platforms.begin(); it != platforms.end(); ++it)
        {
            const Platform& plat = it->second;

            cout << setw(10) << it->first;

            if (plat.isOccupied)
            {
                cout << setw(12) << "OCCUPIED"
                     << setw(15) << plat.currentTrain.trainId
                     << setw(20) << plat.currentTrain.trainName;
            }
            else
            {
                cout << setw(12) << "FREE"
                     << setw(15) << "---"
                     << setw(20) << "---";
            }

            cout << endl;
        }

        cout << endl;
    }

    void displayHistory() const
    {
        cout << "\n=== PLATFORM HISTORY ===\n";

        map<int, Platform>::const_iterator it;

        for (it = platforms.begin(); it != platforms.end(); ++it)
        {
            cout << "\nPlatform "
                 << it->first
                 << endl;

            const vector<pair<Train, string> >& hist =
                it->second.history;

            for (size_t i = 0; i < hist.size(); i++)
            {
                cout << hist[i].first.trainId
                     << " "
                     << hist[i].first.trainName
                     << " at "
                     << hist[i].second
                     << endl;
            }
        }
    }

    void summary() const
    {
        int occupied = 0;

        map<int, Platform>::const_iterator it;

        for (it = platforms.begin(); it != platforms.end(); ++it)
        {
            if (it->second.isOccupied)
                occupied++;
        }

        cout << "\n=== SYSTEM SUMMARY ===\n";

        cout << "Total Platforms : "
             << totalPlatforms << endl;

        cout << "Occupied : "
             << occupied << endl;

        cout << "Free : "
             << totalPlatforms - occupied
             << endl;

        cout << "Allocated : "
             << allocatedCount
             << endl;

        cout << "Waitlisted : "
             << waitlistedCount
             << endl;
    }
};

int main()

{
    
    TrainPlatformSystem system(4);

    vector<Train> trains;

    trains.push_back(
        Train("TRN-101","Rajdhani Express",
        TrainType::EXPRESS,
        "Delhi","Mumbai",
        "06:00","06:45",45)
    );

    trains.push_back(
        Train("TRN-102","Shatabdi Express",
        TrainType::EXPRESS,
        "Mumbai","Pune",
        "07:10","07:55",45)
    );

    trains.push_back(
        Train("TRN-103","Mumbai Mail",
        TrainType::PASSENGER,
        "Kolkata","Mumbai",
        "08:30","09:15",45)
    );

    trains.push_back(
        Train("TRN-104","Deccan Queen",
        TrainType::PASSENGER,
        "Pune","Mumbai",
        "09:00","09:50",50)
    );

    trains.push_back(
        Train("TRN-105","Goods Express",
        TrainType::FREIGHT,
        "Chennai","Delhi",
        "09:30","10:30",60)
    );

    trains.push_back(
        Train("TRN-106","City Local",
        TrainType::LOCAL,
        "Thane","CST",
        "10:00","10:25",25)
    );

    for (size_t i = 0; i < trains.size(); i++)
    {
        system.allocatePlatform(trains[i]);
    }

    system.displayStatus();

    system.freePlatform(1);
    system.displayStatus();

    system.freePlatform(3);
    system.displayStatus();

    system.displayHistory();
    system.summary();

    return 0;
}