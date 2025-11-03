// https://kurs.oi.edu.pl/B-proste-algorytmy/B6-sortowanie/
//Algorytmy sortujące
//https://eduinf.waw.pl/inf/alg/003_sort/0001.php

// Bucket Sort https://eduinf.waw.pl/inf/alg/003_sort/0020.php 
// wg. powyższej strony jest najszybsze
// Bogo Sort https://pl.wikipedia.org/wiki/Bogosort - sortowanie głupie do implementacji

#include <iostream>
#include <vector>
#include <chrono>					// obliczanie czasu sortowania
#include <map>
using namespace std;

class MySort
{
public:	
	void myBubbleSort();			// sortowanie bąbelkowe
	void mySelectionSort();			// sortowanie przez wybieranie
	//void myInsertionSort();		// do implementacji
	//void myBucketSort();			// do implementacji
	//void myBogoSort();			// do implementacji
	void getData();					// pobieranie danych
	void getSortTimeDuration();		// wypisywanie czasów sortowań 
private:
	int n = 0;						// ilość liczb do posortowania
	vector<int> tab;				// liczby do posortowania
	map<string, int> sortTimeMap;	// czas sortowań
};

void MySort::myBubbleSort()
{
	// Start measuring time
	auto begin = std::chrono::high_resolution_clock::now();

	int tmp = 0;

	// sortowanie
	for (size_t i = 0; i < n - 1 ; i++)
	{
		for (size_t j = 0; j < n - 1 - i; j++)
		{
			if (tab[j] > tab[j + 1]) {
				tmp = tab[j];
				tab[j] = tab[j + 1];
				tab[j + 1] = tmp;
			}
		}
	}

	// Stop measuring time and calculate the elapsed time
	auto end = std::chrono::high_resolution_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

	// wypisujemy posortowane liczby
	cout << endl << "Bubble Sort:" << endl;

	for (size_t i = 0; i < n; i++)
	{
		cout << tab[i] << " ";
	}

	sortTimeMap["Bubble Sort"] = elapsed.count();
}

void MySort::mySelectionSort()
{

	// Start measuring time
	auto begin = std::chrono::high_resolution_clock::now();

	int tmp = 0;

	// sortowanie
	for (size_t i = 0; i < n ; i++)
	{
		// index najwiekszego elementu tablicy, 
		// zakladamy, że to pierwszy element w tablicy
		int max = 0;
		// szukamy najwiekszego elementu w podtablicy od 1 do n-i
		for (size_t j = 1; j < n - i; j++)
		{
			if (tab[j] > tab[max]) {
				max = j;
			}
		}

		// zamieniamy miejscami końcowy element podtablicy ze znalezionym max
		tmp = tab[n - 1 - i];
		tab[n - 1 - i] = tab[max];
		tab[max] = tmp;
	}


	// Stop measuring time and calculate the elapsed time
	auto end = std::chrono::high_resolution_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
	
	// wypisujemy posortowane liczby
	cout << endl << "Selection Sort: " << endl;

	for (size_t i = 0; i < n; i++)
		{
			cout << tab[i] << " ";
		}
	
	sortTimeMap["Selection Sort"] = elapsed.count();	
}



void MySort::getData()
{

	// pobieramy ilość liczb do posortowania
	cin >> n;
	int tmp = 0;

	// pobieramy liczby
	for (size_t i = 0; i < n; i++)
	{
		cin >> tmp;
		tab.push_back(tmp);
	}
}

void MySort::getSortTimeDuration()
{
	cout << endl;
	for (map<string, int>::iterator it = sortTimeMap.begin(); it != sortTimeMap.end(); ++it)
		cout << it->first << " => " << it->second << '\n';

}


int main()
{
	MySort mysort;
	mysort.getData();
	mysort.myBubbleSort();
	mysort.mySelectionSort();
	mysort.getSortTimeDuration();
}
