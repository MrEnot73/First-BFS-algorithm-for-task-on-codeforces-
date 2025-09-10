#include <iostream>
#include <vector>
#include <map>
#include <queue>
using namespace std;
void bfs(vector<vector<int>> &graph, int index, map<pair<int, int>, int> &pairs, vector<bool> &is_visited)
{
	queue<pair<int, int>> q;
	q.push({ index , index});
	int previous = index;
	while (!q.empty())
	{
		int ind;
		int n = graph[ind = q.front().first].size();
		is_visited[ind] = 1;
		previous = q.front().second;
		for (int i = 0; i < n; ++i)
		{
			if (!is_visited[graph[ind][i]])
			{
				is_visited[graph[ind][i]] = 1;
				q.push({ graph[ind][i], ind });
			}
			else if(previous != graph[ind][i])
				pairs.erase(make_pair(max(ind, graph[ind][i]), min(ind, graph[ind][i])));
		}
		q.pop();
	}
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin >> t;
	while (--t >= 0)
	{
		int n;
		cin >> n;
		vector<vector<int>> graph(n * 2);
		vector<bool> is_visited(n * 2, 0);
		map<pair<int, int>, int> pairs;
		for (int i = 0; i < n; ++i)
		{
			int edges1, edges2;
			cin >> edges1 >> edges2;
			graph[--edges1].push_back(--edges2);
			graph[edges2].push_back(edges1);
			if (edges1 < edges2)
				swap(edges1, edges2);
			pairs.insert({ make_pair(edges1, edges2), i + 1 });
		}
		for (int i = 0; i < n * 2; ++i)
			if (!is_visited[i] && graph[i].size() > 0)
				bfs(graph, i, pairs, is_visited);
		cout << pairs.size() << '\n';
		for (map<pair<int, int>, int>::iterator it = pairs.begin(); it != pairs.end(); ++it)
			cout << it->second << ' ';
		cout << '\n';
	}
}
