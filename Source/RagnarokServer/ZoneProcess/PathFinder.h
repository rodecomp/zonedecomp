// CPathFinder, CPathInfo, CPriorityQueue and PathNode (PathFinder.cpp, base build PDB): the A* search over a map's
// cells (CMapRes::m_pathFinder, one per map) and the path an actor walks: its cells with the time it reaches each.
#pragma once
#include <algorithm>
#include <map>
#include <vector>

class CMapRes;
class CPathInfo;

struct PathCell
{
	int x;
	int y;
	int dir;
	unsigned long time;
};

struct PathNode
{
	int x;
	int y;
	PathNode* parent;
	int cost;
	int total;
	int type;  // 0 new, 1 open, 2 closed
	int dir;
};

class CPriorityQueue
{
public:
	class NodeTotalGreater
	{
	public:
		int operator()(PathNode* in_Left, PathNode* in_Right) const { return in_Left->total > in_Right->total; }
	};
	// OFFSET: 0x0069CB16
	// FUNCTION: fn_16860
	PathNode* Pop()
	{
		PathNode* node = heap.front();
		std::pop_heap(heap.begin(), heap.end(), NodeTotalGreater());
		heap.pop_back();
		return node;
	}
	void Clear() { heap.clear(); }
	void Push(PathNode* in_Node);
	bool Empty() const { return heap.empty(); }

	std::vector<PathNode*> heap;
	void Reset();
	void UpdateNode(PathNode* node);
};

class CPathFinder
{
public:
	CPathFinder();
	~CPathFinder();
	void Reset();
	void SetMap(CMapRes* in_Map);
	int FindPath(unsigned long in_Time, int in_StartX, int in_StartY, int in_StartSubX, int in_StartSubY, int in_DestX,
		int in_DestY, int in_Speed, CPathInfo* out_Path);
private:
	int GetMapWidth();
	int ProcessNode(PathNode* in_Current, int in_Cost, int in_X, int in_Y, int in_Dir);
	void BuildResultPath(unsigned long in_Time, PathNode* in_Goal, int in_Speed, CPathInfo* out_Path);
	unsigned long GetSecondNodeArrivalTime(unsigned long in_Time, CPathInfo* in_Path, int in_Speed);
	PathNode* GetNewNode();
	PathNode* GetNode(int in_X, int in_Y);
	void AddNode(PathNode* in_Node);

	CMapRes* m_mapData;  // +0
	int m_destX;  // +4
	int m_destY;  // +8
	int m_poolCount;  // +0xc
	PathNode m_nodePool[60];  // +0x10
	std::map<int, PathNode*> m_masterNodes;  // +0x6a0
	CPriorityQueue m_openNodes;  // +0x6b0
	int GetHeuristicCost(int in_X, int in_Y);
	PathNode* FindNode(int in_X, int in_Y);
};

void TransformCellPosFloatPos(float& out_Pos, int in_Cell, int in_Sub);

// OFFSET: 0x004A0AEF
// FUNCTION: fn_04362
inline void TransformFloatPosCellPos(float in_Pos, int& out_Cell, int& out_Sub)
{
	if (in_Pos <= 0.0f)
	{
		out_Cell = 0;
		out_Sub = 0;
	}
	else
	{
		in_Pos += 0.5f;
		out_Cell = (int)in_Pos;
		out_Sub = (int)((in_Pos - out_Cell) * 16.0f);
	}
}

class CPathInfo
{
public:
	CPathInfo();
	int GetPos(int in_Unused, int in_Time, float& out_X, float& out_Y, int& out_Dir);
	int GetNextPos(unsigned long in_Time, int& out_X, int& out_Y);
	void SetStartCellNumber(int in_Cell);
	void SetStartPointX(float in_X);
	void SetStartPointY(float in_Y);
	float GetStartPointX();
	float GetStartPointY();
	unsigned long GetTotalExpectedMovingTime();
	int IsBackDestination();
	void Reset();
protected:
	void ResetStartCell();
	friend class CPathFinder;
public:
protected:

	std::vector<PathCell> m_pathData;
	int m_startCell;
	float m_startPointX;
	float m_startPointY;
};
