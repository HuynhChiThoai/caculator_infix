// Huỳnh Chí Thoại
// 24120457
// 24CTT5

#include <stdio.h>
#include "SoNguyenLon.h"
#include "string.h"
#include "Stack&Queue.h"

int main()
{
	Queue q;
	TaoQueue(q);
	FILE* fp;
	XoaOutput();
	fopen_s(&fp, "input.txt", "rt");
	if (fp == NULL) return 0;
	char buffer[256] = { 0 };
	printf("Dang hau to cua cac phep toan tren\n");
	while (fgets(buffer, 256, fp) != NULL)
	{
		TrungTo_HauTo(buffer, q); 
	}
	printf("Ket qua cua phep toan da luu vao file output.txt\n");
	fclose(fp);
	return 0;
}