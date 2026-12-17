#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <utility>
#include <string>

using namespace std;

void generate_random_data(vector<int>& arr)
{
	mt19937 gen(67);
	uniform_int_distribution<> dist(1, 1000000);
	for (int i = 0; i < arr.size(); i++)
	{
		arr[i] = dist(gen);
	}
}

void best_case(vector<int>& arr)
{
	for (int i = 0; i < arr.size(); i++)
	{
		arr[i] = i;
	}
}

void worst_case(vector<int>& arr)
{
	int n = (int)arr.size();
	for (int i = 0; i < n; i++)
	{
		arr[i] = n - i;
	}
}

void quickSort(vector<int>& arr, int low, int high)
{
	if (low >= high) return;

	int i = low;
	int j = high;
	int pivot = arr[(low + high) / 2];

	while (i <= j)
	{
		while (arr[i] < pivot) ++i;
		while (arr[j] > pivot) --j;

		if (i <= j)
		{
			swap(arr[i], arr[j]);
			++i;
			--j;
		}
	}

	if (low < j)  quickSort(arr, low, j);
	if (i < high) quickSort(arr, i, high);
}

void merge(vector<int>& arr, int left, int mid, int right)
{
	int n1 = mid - left + 1;
	int n2 = right - mid;

	vector<int> L(n1), R(n2);

	for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
	for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

	int i = 0, j = 0, k = left;

	while (i < n1 && j < n2)
	{
		if (L[i] <= R[j])
			arr[k++] = L[i++];
		else
			arr[k++] = R[j++];
	}

	while (i < n1) arr[k++] = L[i++];
	while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int left, int right)
{
	if (left >= right) return;

	int mid = left + (right - left) / 2;

	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	merge(arr, left, mid, right);
}

pair<double, pair<double, double>> test_sorting(const vector<int>& data)
{
	vector<int> vec_quick = data;
	vector<int> vec_merge = data;
	vector<int> vec = data;
	auto start_quick = chrono::high_resolution_clock::now();
	quickSort(vec_quick, 0, (int)vec_quick.size() - 1);
	auto end_quick = chrono::high_resolution_clock::now();
	double time_quick = chrono::duration_cast<chrono::microseconds>(end_quick - start_quick).count();

	auto start_merge = chrono::high_resolution_clock::now();
	mergeSort(vec_merge, 0, (int)vec_merge.size() - 1);
	auto end_merge = chrono::high_resolution_clock::now();
	double time_merge = chrono::duration_cast<chrono::microseconds>(end_merge - start_merge).count();

	auto start_vec = chrono::high_resolution_clock::now();
	sort(vec.begin(), vec.end());
	auto end_vec = chrono::high_resolution_clock::now();
	double time_vec = chrono::duration_cast<chrono::microseconds>(end_vec - start_vec).count();
	return { time_quick, {time_merge, time_vec} };
}

void add_to_file(const vector<double>& res, int n, string type, ofstream& file)
{
	file << type << ";" << n << ";";
	for (size_t k = 0; k < res.size(); k++)
	{
		string s = to_string(res[k]);
		s.resize(s.find('.') + 3);
		replace(s.begin(), s.end(), '.', ',');
		file << s << ";";
	}
	file << "\n";
}

int main()
{
	const int TEST_RUNS = 20;

	ofstream file_sort("sorting_quick_merge.csv");
	file_sort << "type;size;quick_sort;merge_sort;std_sort\n";

	vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 15000, 20000, 25000, 30000 };

	for (int size : sizes)
	{
		{
			vector<int> data(size);
			best_case(data);

			double avg_quick = 0, avg_merge = 0, avg_std = 0;
			for (int t = 0; t < TEST_RUNS; ++t)
			{
				auto res = test_sorting(data);
				avg_quick += res.first;
				avg_merge += res.second.first;
				avg_std += res.second.second;
			}
			add_to_file({ avg_quick / TEST_RUNS, avg_merge / TEST_RUNS, avg_std / TEST_RUNS }, size, "best", file_sort);
		}

		{
			vector<int> data(size);
			worst_case(data);

			double avg_quick = 0, avg_merge = 0, avg_std = 0;
			for (int t = 0; t < TEST_RUNS; ++t)
			{
				auto res = test_sorting(data);
				avg_quick += res.first;
				avg_merge += res.second.first;
				avg_std += res.second.second;
			}
			add_to_file({ avg_quick / TEST_RUNS, avg_merge / TEST_RUNS, avg_std / TEST_RUNS }, size, "worst", file_sort);
		}

		{
			vector<int> data(size);
			generate_random_data(data);

			double avg_quick = 0, avg_merge = 0, avg_std = 0;
			for (int t = 0; t < TEST_RUNS; ++t)
			{
				auto res = test_sorting(data);
				avg_quick += res.first;
				avg_merge += res.second.first;
				avg_std += res.second.second;
			}
			add_to_file({ avg_quick / TEST_RUNS, avg_merge / TEST_RUNS, avg_std / TEST_RUNS }, size, "average", file_sort);
		}

		cout << "size = " << size << " done" << endl;
	}

	file_sort.close();
	return 0;
}
// 
//int main()
//{
//	vector<int> vec;
//	int n = 10;
//	for (int i = 0; i < n; i++) {
//		int x;
//		cin >> x;
//		vec.push_back(x);
//	}
//	quickSort(vec, 0, vec.size() - 1);
//	for (int x : vec) {
//		cout << x << " ";
//	}
//}