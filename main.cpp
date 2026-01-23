#include <thread>
#include <queue>
#include <condition_variable>
#include <mutex>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>

std::vector<int> LoadCSV(const std::string& filePath)
{
	std::vector<int> result;

	std::ifstream file(filePath);
	if (!file.is_open()) {
		return result;
	}

	std::string line;
	while (std::getline(file, line))
	{
		std::stringstream ss(line);
		std::string cell;

		while (std::getline(ss, cell, ','))
		{
			result.push_back(std::stoi(cell));
		}
	}

	return result;
}


int main()
{
	std::mutex mutex;
	std::condition_variable condition;
	std::queue<int> q;
	bool exit = false;
	bool requestLoadCSV = true;
	bool isGameEnd = false;
	std::vector<int> g_mapData;
	bool g_csvLoaded = false;
	bool loadedOnce = false;


	//バックグラウンドループ
	std::thread th([&]()
		{
			while (!exit)
			{
				std::unique_lock<std::mutex> uniqueLock(mutex);

				//CSV読み込みの指示を待つ
				condition.wait(uniqueLock, [&]() {return !q.empty() || exit; });

				if (exit)
				{
					break;
				}

				//指示を受け取る
				q.pop();
				uniqueLock.unlock();
				//CSVを読み込む
				//auto data = LoadCSV("PG3_06_02.csv");

				//// 読み取れているか確認
				//for (int v : data)
				//{
				//	std::cout << v << " ";
				//}
				//std::cout << std::endl;
				if (!loadedOnce)
				{
					auto data = LoadCSV("PG3_06_02.csv");

					for (int v : data)
						std::cout << v << " ";
					std::cout << std::endl;

					loadedOnce = true;
				}

			}
		});

	//メインループ
	while (true)
	{
		//CSV読み込み
		if (requestLoadCSV)
		{
			std::unique_lock<std::mutex> uniqueLock(mutex);
			q.push(1);//CSVロード
			condition.notify_all();
		}
		//終了
		if (isGameEnd)
		{
			break;
		}
	}

	exit = true;
	th.join();
	return 0;
}
