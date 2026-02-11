//============================================================================
// Name        : Assignment_1.cpp
// Author      : Veda
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include <vector>
#include <unordered_map>
#include <iomanip>
#include <queue>
#include <string>
using namespace std;

class machine
{
private:
	int machineId;
	bool started;
	bool isFaulty;

public:
	machine(int machineId)
	{
		this->machineId = machineId;
		this->started = false;
		this->isFaulty = false;
	}
	bool operator==(const machine &other) const
	{
		return machineId == other.machineId;
	}

	friend class Graph;
};

class Graph
{
	struct MachineHash
	{
		size_t operator()(const machine &m) const
		{
			return hash<int>()(m.machineId);
		}
	};

	unordered_map<machine, vector<machine>, MachineHash> adjList;
	unordered_map<int, bool> visitedBfs; // maps machineId with visited or not :)
	unordered_map<int, bool> visitedDfs; // maps machineId with visited or not :)

public:
	void addEdge(int machineId1, int machineId2)
	{
		machine m1(machineId1);
		machine m2(machineId2);

		// It is undirected by default ;
		adjList[m1].push_back(m2);
		// adjList[m2].push_back(m1) ;
	}

	void createSystem()
	{
		cout << "Enter no. of machines :";
		int machineCnt;
		cin >> machineCnt;

		for (int i = 0; i < machineCnt; i++)
		{
			cout << "Enter machineId :";
			int machineId;
			cin >> machineId;

			bool isConnected = true;
			while (true)
			{
				char ans;
				cout << "Enter connected machineId (Y/N): ";
				cin >> ans;
				if (ans == 'N' || ans == 'n')
					break;

				int machineId2;
				cin >> machineId2;
				addEdge(machineId, machineId2);
			}
		}
	}

	void printSystem()
	{
		cout << left
			 << setw(10) << "MachineID"
			 << setw(10) << "Started"
			 << setw(10) << "Faulty"
			 << "Connected To" << endl;

		cout << string(50, '-') << endl;

		for (const auto &m : adjList)
		{
			const machine &m1 = m.first;
			const vector<machine> &neighbors = m.second;

			cout << left
				 << setw(10) << m1.machineId
				 << setw(10) << (m1.started ? "Yes" : "No")
				 << setw(10) << (m1.isFaulty ? "Yes" : "No");

			if (neighbors.empty())
			{
				cout << "None";
			}
			else
			{
				for (const auto &n : neighbors)
				{
					cout << n.machineId << " ";
				}
			}

			cout << endl;
		}
	}

	machine &getMachine(int id)
	{
		auto it = adjList.find(machine(id));
		return const_cast<machine &>(it->first);
	}

	void configureSystem(int src, bool turnOn)
	{
		cout << "Starting system using BFS from machineId: " << src << endl;

		queue<int> q;
		q.push(src);

		visitedBfs.clear();

		machine &srcMachine = getMachine(src);
		srcMachine.started = turnOn;
		visitedBfs[src] = true;

		// cout << src << "--> " ;

		while (!q.empty())
		{
			int currId = q.front();
			q.pop();

			cout << currId << " --> ";

			machine currMachine(currId);

			for (const auto &neigh : adjList[currMachine])
			{
				int neighId = neigh.machineId;

				if (!visitedBfs[neighId])
				{
					visitedBfs[neighId] = true;
					q.push(neighId);

					machine &realNeigh = getMachine(neighId);
					realNeigh.started = turnOn;
				}
			}
		}

		cout << "end !" << endl;
	}
	void introduceFault()
	{

		if (adjList.empty())
			return;

		// Step 1: store machine IDs
		vector<int> ordered_machine_id;
		for (const auto &p : adjList)
			ordered_machine_id.push_back(p.first.machineId);

		// Step 2: random index
		int n = ordered_machine_id.size();
		int idx = rand() % n;

		// Step 3: mark faulty
		int faultyId = ordered_machine_id[idx];
		machine &faultyMachine = getMachine(faultyId);
		faultyMachine.isFaulty = true;

		cout << "⚠ Fault introduced at machine ID: " << faultyId << endl;
	}
	void dfs(machine &src)
	{
		int id = src.machineId;

		if (visitedDfs[id])
			return;

		visitedDfs[id] = true;

		cout << "Visiting machine " << id;

		if (src.isFaulty)
			cout << "---> FAULT DETECTED";

		cout << endl;

		for (const auto &neigh : adjList[src])
		{
			int neighId = neigh.machineId;
			machine &realNeigh = getMachine(neighId);
			dfs(realNeigh);
		}
	}

	void detectFault(int src)
	{
		cout << "We will detect the Fault in machine using dfs" << endl;

		machine srcM = getMachine(src);

		cout << "Scanning system starting from src : " << src << endl;

		dfs(srcM);
	}
};

int main()
{
	cout << "!!!Hello World!!!" << endl; // prints !!!Hello World!!!
	Graph g1;

	g1.createSystem();
	g1.printSystem();
	cout << "Do u want to start the system ? ";
	string ans;
	cin >> ans;
	int src;

	if ((ans) == "yes")
	{
		cout << "Enter src to start machine :" << endl;
		cin >> src;
		cout << "Starting system ..." << endl;
		g1.configureSystem(src, true);
	}

	g1.printSystem();

	g1.introduceFault() ;

	g1.detectFault(src) ;

	cout << "Do u want to turn the system off ?" ;
	cin >> ans ;
	if ((ans) == "yes")
	{
		cout << "Enter src to stop machine :" << endl;
		cin >> src;
		cout << "Turning off the system ..." << endl;
		g1.configureSystem(src, false);
	}

	cout << "System Turned Off " <<endl ;
	g1.printSystem() ;


	return 0;
}
