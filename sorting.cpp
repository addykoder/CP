#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

bool verify(std::vector<int> a){
	for (int i = 0; i < a.size(); i++){
		if (a[i] != i+1)
			return false;
	}
	return true;
}

void display(std::vector<int>& a){
	std::cout << "[";
	for (int x : a)
		std::cout << x << " ";
	std::cout << "]";
}

void bubble_sort(std::vector<int>& a){
	int s = a.size();

	for (int i = s - 2; i>=0; i--){
		for (int j = 0; j <= i; j++){
			if (a[j] > a[j+1]) std::swap(a[j], a[j+1]);
		}
	}
}

void selection_sort(std::vector<int>& a){
	int writer = 0;
	int s = a.size();
	int minI;

	while (writer < s - 1)
	{
		minI = writer;
		for (int reader = writer + 1; reader < s; reader++)
			if (a[reader] < a[minI]) minI = reader;
		std::swap(a[writer], a[minI]);
		writer++;
	}
}

void insertion_sort(std::vector<int>& a){

	int s = a.size();
	for (int reader = 1; reader < s; reader++) {
		int swapper = reader;
		while (a[swapper] < a[swapper - 1])
		{
			std::swap(a[swapper], a[swapper - 1]);
			swapper--;
			if (swapper == 0)
				break;
		}
	}
}

void merge_sort(std::vector<int>& arr, int start, int end, std::vector<int>& buffer){

	int size = end - start + 1;
	if(size<=1) return;

	// all are inclusive bounds
	int a_start = start, a_end = start + size / 2 - 1;
	int b_start = start + size/2, b_end = end;

	int a_size = size / 2;
	int b_size = size - size / 2;

	// applying merge to the parts of array
	merge_sort(arr, a_start, a_end, buffer);
	merge_sort(arr, b_start, b_end, buffer);

	// merging the parts using buffer
	int writer = 0;
	int r1 = 0, r2 = 0;

	// writing into the buffer
	while(r1<a_size || r2<b_size){
		if (r1 < a_size && r2 < b_size)
		{
			if (arr[a_start + r1] < arr[b_start + r2])
				buffer[writer++] = arr[a_start + r1++];
			else
				buffer[writer++] = arr[b_start + r2++];
		}
		else if(r1<a_size){
			buffer[writer++] = arr[a_start + r1++];
		}
		else if(r2<b_size){
			buffer[writer++] = arr[b_start + r2++];
		}
	}

	// copying the buffer data back into the array;
	for (int i = 0; i < writer; i++)
		arr[start + i] = buffer[i];
}

void quick_sort(std::vector<int>&arr, int start, int end){

	int size = end - start + 1;
	if (size <= 1)
		return;

	int i = start - 1;
	int j = start;

	while(j<start+size-1){
		if (arr[j] < arr[end])
			std::swap(arr[++i], arr[j]);
		j++;
	}
	std::swap(arr[i + 1], arr[end]);


	quick_sort(arr, start, i);
	quick_sort(arr, i + 2, end);

}

int main(){

	std::vector<int> a;
	for (int i = 1; i < 100000000; i++){
		a.push_back(i);
	}
	
	std::cout << "Shuffling array...\n";

	// shuffling the array
	std::random_device rd;
  std::mt19937 g(rd());
	std::shuffle(a.begin(), a.end(), g);

	std::cout << "Array Shuffled\n";

	std::cout << "Started Sorting...\n";

	quick_sort(a, 0, a.size() - 1);

	std::vector<int> buffer;
	buffer.reserve(a.size());
	// merge_sort(a, 0, a.size() - 1, buffer);

	std::cout << "Sorted.\n";

	if(verify(a))
		std::cout << "CORRECT\n";
	else
		std::cout << "INCORRECT\n";

	return 0;
}
