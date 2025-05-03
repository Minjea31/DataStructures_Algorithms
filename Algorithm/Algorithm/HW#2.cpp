#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>

using namespace std;

#define LENGTH 100


void Input(int* A)
{
	for (int i = 0; i < LENGTH; i++)
	{
		A[i] = rand() % 100 + 1;
	}
}


void Output(int* A)
{
	cout << "Result : ";
	for (int i = 0; i < LENGTH; i++)
		cout << A[i] << " ";
	cout << "\n";
}


void InsertionSort(int* A)
{
	for (int j = 1; j < LENGTH; j++)
	{
		int key = A[j];
		int i = j - 1;
		while ((i >= 0) && (A[i] > key))
		{
			A[i + 1] = A[i];
			i--;
		}
		A[i + 1] = key;
	}
}


void BubbleSort(int* A)
{
	for (int i = 0; i < LENGTH - 1; i++)
	{
		for (int j = LENGTH - 1; j > i; j--)
		{
			if (A[j] < A[j - 1])
			{
				int temp = A[j];
				A[j] = A[j - 1];
				A[j - 1] = temp;
			}
		}
	}
}


void Merge(int* A, int p, int q, int r)
{
	int n1 = q - p + 1;
	int n2 = r - q;
	int* L = new int[n1 + 1];
	int* R = new int[n2 + 1];

	for (int i = 0; i < n1; i++)
	{
		L[i] = A[p + i];
	}
	for (int j = 0; j < n2; j++)
	{
		R[j] = A[q + j + 1];
	}
	L[n1] = INT_MAX;
	R[n2] = INT_MAX;

	int i = 0;
	int j = 0;
	for (int k = p; k < (r + 1); k++)
	{
		if (L[i] <= R[j])
		{
			A[k] = L[i];
			i++;
		}
		else
		{
			A[k] = R[j];
			j++;
		}
	}
}


void Merge_Sort(int* A, int p, int r)
{
	if (p < r)
	{
		int q = (p + r) / 2;
		Merge_Sort(A, p, q);
		Merge_Sort(A, q + 1, r);
		Merge(A, p, q, r);
	}
}


int Partition(int* A, int p, int r)
{
	int x = A[r];
	int i = p - 1;
	for (int j = p; j < r; j++)
	{
		if (A[j] >= x)
		{
			i++;
			int temp = A[i];
			A[i] = A[j];
			A[j] = temp;
		}
	}
	int temp = A[r];
	A[r] = A[i+1];
	A[i + 1] = temp;
	return i + 1;

}

void Quick_Sort(int* A, int p, int r)
{
	if (p < r)
	{
		int q = Partition(A, p, r);
		Quick_Sort(A, p, q - 1);
		Quick_Sort(A, q + 1, r);
	}
}

int heap_size = LENGTH -1;

int Left(int i)
{
	return 2 * i + 1;
}

int Right(int i)
{
	return 2 * i + 1 + 1;
}

void Max_Heapify(int* A, int i)
{
	int l = Left(i);
	int r = Right(i);

	int large = 0;
	if (l <= heap_size && A[l] > A[i])
	{
		large = l;
	}
	else
	{
		large = i;
	}
	if (r <= heap_size && A[r] > A[large])
	{
		large = r;
	}
	if (large != i)
	{
		int temp = A[i];
		A[i] = A[large];
		A[large] = temp;
		Max_Heapify(A, large);
	}
}

void Build_Max_Heap(int* A)
{
	heap_size = LENGTH -1;
	for (int i = (LENGTH - 1) / 2; i >= 0; i--)
	{
		Max_Heapify(A, i);
	}
}

void Heap_Sort(int* A)
{
	Build_Max_Heap(A);
	for (int i = LENGTH - 1; i >= 1; i--)
	{
		int temp = A[0];
		A[0] = A[i];
		A[i] = temp;
		heap_size = heap_size-1;
		Max_Heapify(A, 0);
	}
}

void Selection()
{
	int A[LENGTH] = { 0 };

	Input(A);

	cout << "1 : InsertionSort \n2 : BubbleSort \n3 : MergeSort \n4 : Quick_Sort \n5 : Heap_Sort \n선택해주세요 : ";
	int Sel = 0;
	cin >> Sel;

	while (Sel != 1 && Sel != 2 && Sel != 3 && Sel != 4 && Sel != 5)
	{
		cout << "1 : InsertionSort \n2 : BubbleSort \n3 : MergeSort \n4 : Quick_Sort \n5 : Heap_Sort\n선택해주세요 : ";
		cin >> Sel;
	}

	switch (Sel)
	{
	case 1:
		cout << "\nInsertionSort 를 실행합니다.\n\n";
		InsertionSort(A);
		break;
	case 2:
		cout << "\nBubbleSort 를 실행합니다.\n\n";
		BubbleSort(A);
		break;
	case 3:
		cout << "\nMergeSort 를 실행합니다.\n\n";
		Merge_Sort(A, 0, LENGTH -1);
		break;
	case 4:
		cout << "\nQuickSort 를 실행합니다.\n\n";
		Quick_Sort(A, 0, LENGTH - 1);
		break;
	case 5:
		cout << "\nHeapSort 를 실행합니다.\n\n";
		Heap_Sort(A);
		break;
	}
	Output(A);
}


int main()
{
	Selection();
	return 0;
}