#include "SoNguyenLon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* Cong(char* x, char* y)
{
	if (y[0] == '-')
	{
		int len = strlen(y);
		char* temp = new char[len];
		temp[len - 1] = '\0';
		strcpy_s(temp, len, y + 1);
		return Tru(temp, x);
	}
	if (x[0] == '-')
	{
		int len = strlen(x);
		char* temp = new char[len];
		temp[len - 1] = '\0';
		strcpy_s(temp, len, x + 1);
		return Tru(temp, y);
	}
	int lenX = strlen(x);
	int lenY = strlen(y);
	int lenMax = lenX;
	if (lenX < lenY) lenMax = lenY;

	char* Tong = new char[lenMax+2];
	Tong[lenMax + 1] = '\0';

	int n = 0, i = lenX - 1, j = lenY -1 , k = lenMax;
	while (i >= 0 || j >= 0 || n > 0)
	{
		int a = 0;
		if (i >= 0) a = x[i] - '0';
		int b = 0; 
		if (j >= 0) b = y[j] - '0';
		int sum = a + b + n;
		Tong[k] = (sum % 10) + '0';
		n = sum / 10;
		i--;
		j--;
		k--;
	}
	if (n > 0)
	{
		Tong[0] = n + '0';
		return Tong;
	}
	else
	{
		char* temp = new char[lenMax + 1];
		strcpy_s(temp, lenMax + 2, Tong + 1);
		delete[]Tong;
		return temp;
	}
}
int SoSanh(char* x, char* y)
{
	int lenX = strlen(x);
	int lenY = strlen(y);
	if (lenX > lenY) return 1;
	if (lenX < lenY) return -1;
	for (int i = 0; i < lenX; i++)
	{
		if (x[i] > y[i]) return 1;
		if (x[i] < y[i]) return -1;
	}
	return 0;
}
char* Tru(char* x, char* y)
{
	if (x[0] == '-')
	{
		int len = strlen(x);
		char* temp = new char[len];
		temp[len - 1] = '\0';
		strcpy_s(temp, len, x + 1);
		return Cong(temp, y);
	}
	int KiemTraAm = 0;
	int sosanh = SoSanh(x, y);
	
	if (sosanh == 0)
	{
		char* temp = new char[2];
		strcpy_s(temp, 2, "0");
		return temp;
	}
	else if (sosanh == 1)
	{
		char* temp = x;
		x = y;
		y = temp;
		KiemTraAm = 1;
	}
	int lenMax = strlen(y);
	char* Hieu = new char[lenMax + 1];
	Hieu[lenMax] = '\0';
	int n = 0, i = strlen(y) - 1, j = strlen(x) - 1, k = lenMax - 1;
	while (k >= 0)
	{
		int a = 0;
		if (i >= 0) a = y[i] - '0';
		int b = 0;
		if (j >= 0) b = x[j] - '0';
		int temp = a - b - n;
		if (temp < 0)
		{
			temp += 10;
			n = 1;
		}
		else
		{
			n = 0;
		}
		Hieu[k] = temp + '0';
		i--; 
		j--;
		k--;
	}
	char* temp = Hieu;
	while (*temp == '0' && *(temp + 1) != '\0')
	{
		temp++;
	}
	if (temp != Hieu)
	{
		int len = strlen(temp);
		char* KetQua = new char[len + 1];
		strcpy_s(KetQua, len + 1, temp);
		delete[]Hieu;
		Hieu = KetQua;
	}
	if (KiemTraAm)
	{
		int len = strlen(Hieu);
		char* KetQua = new char[len + 2];
		strcpy_s(KetQua + 1, len + 2, temp);
		KetQua[0] = '-';
		delete[]Hieu;
		Hieu = KetQua;
	}
	return Hieu;
}
void DaoNguocChuoi(char* str)
{
	int len = strlen(str);
	for (int i = 0; i < len / 2; i++)
	{
		char temp = str[i];
		str[i] = str[len - i - 1];
		str[len - i - 1] = temp;
	}
}
char* Nhan(char* x, char* y)
{
	int lenX = strlen(x);
	int lenY = strlen(y);
	int lenMax = lenX + lenY;
	
	int* Tich = new int[lenMax];
	for (int i = 0; i < lenMax; i++)
	{
		Tich[i] = 0;
	}
	DaoNguocChuoi(x);
	DaoNguocChuoi(y);
	for(int i = 0;i < lenX; i++)
	{
		for (int j = 0; j < lenY; j++)
		{
			int a = x[i] - '0';
			int b = y[j] - '0';
			Tich[i + j] += a * b;
			if (Tich[i + j] >= 10)
			{
				Tich[i + j + 1] += Tich[i + j] / 10;
				Tich[i + j] = Tich[i + j] % 10;
			}
		}
	}
	int len = lenMax;
	while (len > 1 && Tich[len - 1] == 0)
	{
		len--;
	}

	char* KetQua = new char[len + 1];
	for (int i = 0; i < len; i++)
	{
		KetQua[i] = Tich[len - i - 1] + '0';
	}
	KetQua[len] = '\0';
	delete[]Tich;
	return KetQua;
}
char* Chia(char* x, char* y)
{
	if (SoSanh(x, y) == 1)
	{
		char* temp = new char[2];
		strcpy_s(temp, 2, "0");
		return temp;
	}

	int lenX = strlen(x);
	int lenY = strlen(y);
	char* phanThuong = new char[lenY + 1];
	for (int i = 0; i < lenY; i++)
	{
		phanThuong[i] = '0';
	}
	phanThuong[lenY] = '\0';
	char* phanDu = new char[lenY + 1];
	strcpy_s(phanDu, lenY + 1, "0");

	int k = 0;
	for (int i = 0; i < lenY; i++)
	{
		int len = strlen(phanDu);
		phanDu[len] = y[i];
		phanDu[len + 1] = '\0';

		while (strlen(phanDu) > 1 && phanDu[0] == '0')
		{
			for (int j = 0; j < strlen(phanDu); j++)
			{
				phanDu[j] = phanDu[j + 1];
			} 
		}

		int count = 0;
		while (SoSanh(phanDu, x) >= 0)
		{
			char* temp = Tru(x, phanDu);
			strcpy_s(phanDu, lenY + 1, temp);
			delete[]temp;
			count++;
		}
		
		phanThuong[k] = count + '0';
		k++;
	}

	phanThuong[k] = '\0';
	while (strlen(phanThuong) > 1 && phanThuong[0] == '0')
	{
		for (int i = 0; i < strlen(phanThuong); i++)
		{
			phanThuong[i] = phanThuong[i + 1];
		}
	}
	delete[]phanDu;
	return phanThuong;
}