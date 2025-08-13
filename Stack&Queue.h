#pragma once
#include "SoNguyenLon.h"

struct Node
{
	SoNguyen data;
	Node* pNext;
};
struct Stack
{
	Node* head;
};
struct Queue
{
	Node* head;
	Node* tail;
};
Node* TaoNodeMoi(SoNguyen x);
bool KiemTraRong(Stack& s);
void TaoStack(Stack& s);
void Push(Stack& s, SoNguyen data);
SoNguyen Pop(Stack& s);
void TaoQueue(Queue& q);
void Enqueue(Queue& q, SoNguyen s);
SoNguyen Dequeue(Queue& q);
void TrungTo_HauTo(const char* TrungTo, Queue q);
void PrintQueue(Queue& q);
void TinhToan(Queue q);
void XoaOutput();
int CacPhepToan(char c);
bool KiemTraToanTu(char c);
int DoUuTien(char c);
SoNguyen Seek(Queue q); 
SoNguyen TaoSoNguyen(char* a);
