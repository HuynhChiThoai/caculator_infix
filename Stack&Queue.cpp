#include "Stack&Queue.h"
#include <stdio.h>
#include <string.h>

Node* TaoNodeMoi(SoNguyen x) {
	Node* p = new Node;
	p->data = x;
	p->pNext = NULL;
	return p;
}
SoNguyen TaoSoNguyen(char* a)
{
	SoNguyen N;
	N.soNguyen = new char[strlen(a) + 1];
	strcpy_s(N.soNguyen, strlen(a) + 1, a);
	return N;
}
bool KiemTraRong(Stack& s)
{
	return s.head == NULL;
}
void TaoStack(Stack& s)
{
	s.head = NULL;
}
void Push(Stack& s, SoNguyen data)
{
	Node* p = TaoNodeMoi(data);
	if (s.head == nullptr)
	{
		s.head = p;
	}
	else
	{
		p->pNext = s.head;
		s.head = p;
	}
}
SoNguyen Pop(Stack& s)
{
	if (s.head == nullptr)
	{
		SoNguyen N;
		N.soNguyen = NULL;
		return N;
	}
	SoNguyen data = s.head->data;
	Node* p = s.head;
	s.head = s.head->pNext;
	/*delete[]p->data.soNguyen;*/
	delete[]p;
	return data;
}
SoNguyen Seek(Stack s)
{
	SoNguyen data = s.head->data;
	return data;
}
void TaoQueue(Queue& q)
{
	q.head = NULL;
	q.tail = NULL;
}
void Enqueue(Queue& q, SoNguyen s)
{
	Node* p = TaoNodeMoi(s);
	if (q.head == NULL)
	{
		q.head = p;
		q.tail = p;
		return;
	}
	q.tail->pNext = p;
	q.tail = p;
}
SoNguyen Dequeue(Queue& q)
{
	if (q.head != NULL)
	{
		SoNguyen data = q.head->data;
		Node* p = q.head;
		q.head = q.head->pNext;
		/*delete[]p->data.soNguyen;*/
		delete[]p;
		return data;
	}
}
SoNguyen Seek(Queue q)
{
	SoNguyen data = q.head->data;
	return data;
}
int DoUuTien(char c)
{
	switch (c) 
	{
		case '+': case '-': return 1;
		case '*': case '/': return 2;
		default: return 0;
	}
}
bool KiemTraToanTu(char c) 
{
	return c == '+' || c == '-' || c == '*' || c == '/';
}
void TrungTo_HauTo(const char* TrungTo, Queue q)
{
	Stack s;
	TaoStack(s);

	char c;
	int i = 0, j = 0;
	while ((c = TrungTo[i]) != '\0')
	{
		if (c >= '0' && c <= '9')
		{
			int e = i, count = 0;
			char x[10000] = { 0 };
			while (TrungTo[e] >= '0' && TrungTo[e] <= '9')
			{
				x[count]= TrungTo[e];
				count++;
				e++;
			}
			x[count] = '\0';
			SoNguyen N = TaoSoNguyen(x);
			Enqueue(q, N);
			i = e;
			continue;
		}
		else if (c == '(')
		{
			char x[2];
			x[0] = '(';
			x[1] = '\0';
			SoNguyen N = TaoSoNguyen(x);
			Push(s, N);
		}
		else if (c == ')')
		{
			char x[2];
			x[0] = '(';
			x[1] = '\0';
			SoNguyen N = TaoSoNguyen(x);
			SoNguyen temp = Pop(s);
			while (strcmp(N.soNguyen, temp.soNguyen) != 0)
			{
				Enqueue(q, temp);
				temp = Pop(s);
			}
			delete[]N.soNguyen;
		}
		else if (KiemTraToanTu(c))
		{
			if (s.head == NULL)
			{
				char x[2];
				x[0] = c;
				x[1] = '\0';
				SoNguyen N = TaoSoNguyen(x);
				Push(s, N);
			}
			else
			{
				SoNguyen M = Seek(s);
				char a = M.soNguyen[0];
				if (!KiemTraToanTu(a))
				{
					char x[2];
					x[0] = c;
					x[1] = '\0';
					SoNguyen N = TaoSoNguyen(x);
					Push(s, N);
				}
				else
				{
					int level = DoUuTien(a);
					int levelX = DoUuTien(c);
					if (level < levelX)
					{
						char x[2];
						x[0] = c;
						x[1] = '\0';
						SoNguyen N = TaoSoNguyen(x);
						Push(s, N);
					}
					else
					{
						while (s.head != NULL)
						{
							SoNguyen H = Seek(s);
							char U = H.soNguyen[0];
							if (!KiemTraToanTu(U)) break;
							SoNguyen temp = Pop(s);
							Enqueue(q, temp);
						}
						char x[2];
						x[0] = c;
						x[1] = '\0';
						SoNguyen N = TaoSoNguyen(x);
						Push(s, N);
					}
				}
			}
		}
		i++;
	}
	while (s.head != NULL)
	{
		SoNguyen temp = Pop(s);
		Enqueue(q, temp);
	}
	PrintQueue(q);
	TinhToan(q);
	
}
void PrintQueue(Queue& q)
{
	Node* temp = q.head;
	while (temp != nullptr) {
		printf("%s ", temp->data.soNguyen);
		temp = temp->pNext;
	}
	printf("\n");
}
int CacPhepToan(char c)
{
	switch (c)
	{
	case '+': return 1;
	case '-': return 2;
	case '*': return 3;
	case '/': return 4;
	default:
		return 0;
	}
}
void TinhToan(Queue q)
{
	Stack s;
	TaoStack(s);
	SoNguyen N;
	do
	{
		N = Dequeue(q);
		char c = N.soNguyen[0];
		if (KiemTraToanTu(c))
		{
			SoNguyen temp;
			int phepToan = CacPhepToan(c);
			SoNguyen K = Pop(s);
			if (s.head != NULL)
			{
				SoNguyen H = Pop(s);
				switch (phepToan)
				{
				case 1:
					temp.soNguyen = Cong(K.soNguyen, H.soNguyen);
					break;
				case 2:
					temp.soNguyen = Tru(K.soNguyen, H.soNguyen);
					break;
				case 3:
					temp.soNguyen = Nhan(K.soNguyen, H.soNguyen);
					break;
				case 4:
					temp.soNguyen = Chia(K.soNguyen, H.soNguyen);
					break;
				}
			}
			else
			{
				char x[2]; 
				x[0] = '0';
				x[1] = '\0';
				SoNguyen H = TaoSoNguyen(x);
				temp.soNguyen = Tru(K.soNguyen, H.soNguyen);
			}
			Push(s, temp);
		}
		else
		{
			Push(s, N);
		}
	} while (q.head != NULL);
	FILE* fp;
	fopen_s(&fp, "output.txt", "a");
	if (fp == NULL) return;
	fputs(s.head->data.soNguyen, fp);
	fputs("\n", fp);
	fclose(fp);

}
void XoaOutput()
{
	FILE* fp;
	fopen_s(&fp, "output.txt", "wt");
	if (fp == NULL)return;
	fclose(fp);
}