// The A* search over a map's cells. LTCG passes most of these functions' `this` and last argument in registers.
#include <windows.h>
#include <mmsystem.h>
#include <cmath>
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include "NCriticalErrorLog.h"
#include <stdlib.h>
#include <string.h>
#include "PathFinder.h"
#include "MapRes.h"

// OFFSET: 0x0069CBEE
// FUNCTION: fn_16862
inline void CPriorityQueue::Push(PathNode* in_Node)
{
	heap.push_back(in_Node);
	std::push_heap(heap.begin(), heap.end(), NodeTotalGreater());
}

// OFFSET: 0x0069C2F1
// FUNCTION: fn_16845
inline void CPathFinder::AddNode(PathNode* in_Node)
{
	m_masterNodes[GetMapWidth() * in_Node->y + in_Node->x] = in_Node;
}


// a cell and sixteenths of a cell to the position of its centre
__forceinline float TransformCellPosFloatPos(int in_Cell, int in_Sub)
{
	float pos = in_Sub * 0.0625f;
	if (in_Cell > 0)
		pos += in_Cell - 0.5f;
	return pos;
}

// OFFSET: 0x0069C20B
// FUNCTION: fn_16842
CPathFinder::CPathFinder()
{
}

// OFFSET: 0x0069C281
// FUNCTION: fn_16844
CPathFinder::~CPathFinder()
{
	Reset();
}

void CPathFinder::SetMap(CMapRes* in_Map)
{
	m_mapData = in_Map;
}

// OFFSET: 0x0069CC12
// FUNCTION: fn_16863
void CPathFinder::Reset()
{
	m_masterNodes.erase(m_masterNodes.begin(), m_masterNodes.end());
	m_openNodes.Reset();
}

// OFFSET: 0x0069C450
// FUNCTION: fn_16848
int CPathFinder::FindPath(unsigned long in_Time, int in_StartX, int in_StartY, int in_StartSubX, int in_StartSubY,
	int in_DestX, int in_DestY, int in_Speed, CPathInfo* out_Path)
{
	m_destX = in_DestX;
	m_destY = in_DestY;
	if (in_StartX == in_DestX && in_StartY == in_DestY)
		return 0;
	if (abs(in_DestX - in_StartX) + abs(in_DestY - in_StartY) > 24)
		return 0;

	out_Path->ResetStartCell();
	Reset();
	m_poolCount = 0;
	PathNode* start = GetNode(in_StartX, in_StartY);
	start->parent = NULL;
	start->cost = 0;
	start->type = 1;
	start->total = GetHeuristicCost(in_StartX, in_StartY);
	m_openNodes.Push(start);

	int count = 0;
	while (!m_openNodes.Empty())
	{
		PathNode* node = m_openNodes.Pop();
		if (node->x == in_DestX && node->y == in_DestY)
		{
			out_Path->SetStartPointX(TransformCellPosFloatPos(in_StartX, in_StartSubX));
			out_Path->SetStartPointY(TransformCellPosFloatPos(in_StartY, in_StartSubY));
			BuildResultPath(in_Time, node, in_Speed, out_Path);
			return 1;
		}
		if (m_mapData->IsConnected(node->x, node->y, node->x + 1, node->y - 1) && !ProcessNode(node, 14, node->x + 1, node->y - 1, 5))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x + 1, node->y) && !ProcessNode(node, 10, node->x + 1, node->y, 6))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x + 1, node->y + 1) && !ProcessNode(node, 14, node->x + 1, node->y + 1, 7))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x, node->y + 1) && !ProcessNode(node, 10, node->x, node->y + 1, 0))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x - 1, node->y + 1) && !ProcessNode(node, 14, node->x - 1, node->y + 1, 1))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x - 1, node->y) && !ProcessNode(node, 10, node->x - 1, node->y, 2))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x - 1, node->y - 1) && !ProcessNode(node, 14, node->x - 1, node->y - 1, 3))
			return 0;
		if (m_mapData->IsConnected(node->x, node->y, node->x, node->y - 1) && !ProcessNode(node, 10, node->x, node->y - 1, 4))
			return 0;
		node->type = 2;
		if (++count > 600)
			return 0;
	}
	return 0;
}

inline void CPriorityQueue::Reset()
{
	heap.erase(heap.begin(), heap.end());
}

// OFFSET: 0x0069C75F
// FUNCTION: fn_16849
int CPathFinder::GetHeuristicCost(int in_X, int in_Y)
{
	return (abs(in_X - m_destX) + abs(in_Y - m_destY)) * 10;
}

// OFFSET: 0x0069CC98
// FUNCTION: fn_16870
void CPriorityQueue::UpdateNode(PathNode* node)
{
	for (std::vector<PathNode*>::iterator iter = heap.begin(); iter != heap.end(); ++iter)
	{
		if ((*iter)->x == node->x && (*iter)->y == node->y)
		{
			std::push_heap(heap.begin(), iter + 1, NodeTotalGreater());
			break;
		}
	}
}

// 2013 and ASB6: with the function FindPath differs
// OFFSET: 0x0069CB3B
// FUNCTION: fn_16861
int CPathFinder::ProcessNode(PathNode* in_Current, int in_Cost, int in_X, int in_Y, int in_Dir)
{
	int cost = in_Current->cost + in_Cost;
	PathNode* node = GetNode(in_X, in_Y);
	if (node == NULL)
		return 0;
	if (node->type != 0)
	{
		if (node->cost > cost)
		{
			node->parent = in_Current;
			node->cost = cost;
			node->total = GetHeuristicCost(in_X, in_Y) + cost;
			node->dir = in_Dir;
			if (node->type == 1)
			{
				m_openNodes.UpdateNode(node);
			}
			else if (node->type == 2)
			{
				node->type = 1;
			}
		}
	}
	else
	{
		node->type = 1;
		node->parent = in_Current;
		node->cost = cost;
		node->total = GetHeuristicCost(in_X, in_Y) + cost;
		node->dir = in_Dir;
		m_openNodes.Push(node);
	}
	return 1;
}

// OFFSET: 0x0069C7E8
// FUNCTION: fn_16851
PathNode* CPathFinder::GetNewNode()
{
	if (m_poolCount >= 59)
		return NULL;
	return &m_nodePool[m_poolCount++];
}

// OFFSET: 0x0069C401
// FUNCTION: fn_16847
PathNode* CPathFinder::FindNode(int in_X, int in_Y)
{
	std::map<int, PathNode*>::iterator iter = m_masterNodes.find(GetMapWidth() * in_Y + in_X);
	if (iter == m_masterNodes.end())
		return NULL;
	return iter->second;
}

// OFFSET: 0x0069C858
// FUNCTION: fn_16853
PathNode* CPathFinder::GetNode(int in_X, int in_Y)
{
	PathNode* node = FindNode(in_X, in_Y);
	if (node != NULL)
		return node;
	node = GetNewNode();
	if (node == NULL)
		return NULL;
	node->type = 0;
	node->x = in_X;
	node->y = in_Y;
	AddNode(node);
	return node;
}

// OFFSET: 0x0069C78D
// FUNCTION: fn_16850
int CPathFinder::GetMapWidth()
{
	__try
	{
		return m_mapData->m_width;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pathfinder.cpp", 0xc0, "GetMapWidth Exception");
	}
	return 0;
}

// OFFSET: 0x0069C32D
// FUNCTION: fn_16846
void CPathFinder::BuildResultPath(unsigned long in_Time, PathNode* in_Goal, int in_Speed, CPathInfo* out_Path)
{
	int count = 0;
	for (PathNode* node = in_Goal; node != NULL; node = node->parent)
		++count;
	std::vector<PathCell>& path = out_Path->m_pathData;
	path.resize(count);
	if (count > 1)
	{
		PathNode* node = in_Goal;
		for (int i = 0; i < count; ++i)
		{
			path[count - i - 1].x = node->x;
			path[count - i - 1].y = node->y;
			path[count - i - 1].dir = node->dir;
			node = node->parent;
		}
		path[0].dir = path[1].dir;
		  // ASB7 0x69c3aa: the last cell keeps its own
		int diagonalSpeed = (int)(in_Speed * (float)1.414f);
		path[0].time = in_Time;
		path[1].time = GetSecondNodeArrivalTime(in_Time, out_Path, in_Speed);
		for (int j = 1; j < count - 1; ++j)
		{
			if (path[j + 1].dir % 2 != 0)
				path[j + 1].time = path[j].time + diagonalSpeed;
			else
				path[j + 1].time = path[j].time + in_Speed;
		}
	}
}

// OFFSET: 0x0069CA65
// FUNCTION: fn_16855
unsigned long CPathFinder::GetSecondNodeArrivalTime(unsigned long in_Time, CPathInfo* in_Path, int in_Speed)
{
	float dx = (float)in_Path->m_pathData[1].x - in_Path->m_startPointX;
	float dy = (float)in_Path->m_pathData[1].y - in_Path->m_startPointY;
	return (unsigned long)(sqrt(dx * dx + dy * dy) * in_Speed) + in_Time;
}

// OFFSET: 0x0069C249
// FUNCTION: fn_16843
CPathInfo::CPathInfo()
{
	ResetStartCell();
	m_pathData.reserve(120);
}

// OFFSET: 0x0069CC58
// FUNCTION: fn_16865
void CPathInfo::ResetStartCell()
{
	m_startCell = 0;
}

// OFFSET: 0x0069C89A
// FUNCTION: fn_16854
int CPathInfo::GetPos(int in_Unused, int in_Time, float& out_X, float& out_Y, int& out_Dir)
{
	unsigned long time = (unsigned long)in_Time;
	if (m_pathData.size() == 0 || m_pathData[0].time > time)
	{
		out_X = (float)m_pathData[0].x;
		out_Y = (float)m_pathData[0].y;
		out_Dir = m_pathData[1].dir;
		return -2;
	}
	unsigned int i = m_startCell;
	for (; i < m_pathData.size() - 1; ++i)
	{
		if (m_pathData[i].time <= time && time < m_pathData[i + 1].time)
		{
			const int elapsedTM = (int)(time - m_pathData[i].time);
			float dx;
			float dy;
			if (i == 0)
			{
				dx = (float)m_pathData[1].x - m_startPointX;
				dy = (float)m_pathData[1].y - m_startPointY;
			}
			else
			{
				dx = (float)(m_pathData[i + 1].x - m_pathData[i].x);
				dy = (float)(m_pathData[i + 1].y - m_pathData[i].y);
			}
			const float elapsed = (float)elapsedTM;
			// each step is rounded to a float before it is added to the start
			float moveX = elapsed * dx / (m_pathData[i + 1].time - m_pathData[i].time);
			if (i == 0)
				out_X = m_startPointX + moveX;
			else
				out_X = m_pathData[i].x + moveX;
			float moveY = elapsed * dy / (m_pathData[i + 1].time - m_pathData[i].time);
			if (i == 0)
				out_Y = m_startPointY + moveY;
			else
				out_Y = m_pathData[i].y + moveY;
			unsigned long half = m_pathData[i].time + (m_pathData[i + 1].time - m_pathData[i].time) / 2;
			if (time < half)
				out_Dir = m_pathData[i].dir;
			else
				out_Dir = m_pathData[i + 1].dir;
			m_startCell = i;
			return i;
		}
	}
	out_Dir = m_pathData[i].dir;
	out_X = (float)m_pathData[i].x;
	out_Y = (float)m_pathData[i].y;
	ResetStartCell();
	return -1;
}

// OFFSET: 0x0069CAE8
// FUNCTION: fn_16859
int CPathInfo::IsBackDestination()
{
	int last = m_pathData.size() - 1;
	if (last < 1)
		return 1;
	unsigned long now = timeGetTime();
	if (m_pathData[last - 1].time > now)
		return 0;
	return 1;
}

// OFFSET: 0x0069C802
// FUNCTION: fn_16852
int CPathInfo::GetNextPos(unsigned long in_Time, int& out_X, int& out_Y)
{
	if (m_startCell + 2U < m_pathData.size() && m_pathData[m_startCell].time <= in_Time
		&& in_Time < m_pathData[m_startCell + 1].time)
	{
		out_X = m_pathData[m_startCell + 2].x;
		out_Y = m_pathData[m_startCell + 2].y;
		return m_startCell + 2;
	}
	return 0;
}

// OFFSET: 0x0069CC76
// FUNCTION: fn_16868
void CPathInfo::SetStartPointX(float in_X)
{
	m_startPointX = in_X;
}

// OFFSET: 0x0069CC87
// FUNCTION: fn_16869
void CPathInfo::SetStartPointY(float in_Y)
{
	m_startPointY = in_Y;
}

void CPathInfo::SetStartCellNumber(int in_Cell)
{
	m_startCell = in_Cell;
}

// OFFSET: 0x0069CACE
// FUNCTION: fn_16856
float CPathInfo::GetStartPointX()
{
	return m_startPointX;
}

// OFFSET: 0x0069CAD2
// FUNCTION: fn_16857
float CPathInfo::GetStartPointY()
{
	return m_startPointY;
}

// OFFSET: 0x0069CAD6
// FUNCTION: fn_16858
unsigned long CPathInfo::GetTotalExpectedMovingTime()
{
	return m_pathData[m_pathData.size() - 1].time - m_pathData[0].time;
}

// OFFSET: 0x0069CC44
// FUNCTION: fn_16864
void CPathInfo::Reset()
{
	m_pathData.erase(m_pathData.begin(), m_pathData.end());
}

