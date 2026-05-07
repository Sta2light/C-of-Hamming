#include <stdio.h>
#include <stdlib.h>
#include <time.h>

hmcode(int y)
{
	int d7, d6, d5, d4, d3, d2, d1, d0, A, B, C, D, hm12, hm11, hm10, hm9, hm8, hm7, hm6, hm5, hm4, hm3, hm2, hm1, code;
	d7 = (y >> 7) & 0x01;
	d6 = (y >> 6) & 0x01;
	d5 = (y >> 5) & 0x01;
	d4 = (y >> 4) & 0x01;
	d3 = (y >> 3) & 0x01;
	d2 = (y >> 2) & 0x01;
	d1 = (y >> 1) & 0x01;
	d0 = (y >> 0) & 0x01;
	A = 0; B = 0; C = 0; D = 0;
	//d7 d6 d5 d4 d3 d2 d1 C d0 B A
	A = A ^ d0 ^ d1 ^ d3 ^ d4 ^ d6;
	B = B ^ d0 ^ d2 ^ d3 ^ d5 ^ d6;
	C = C ^ d1 ^ d2 ^ d3 ^ d7;
	D = D ^ d4 ^ d5 ^ d6 ^ d7;
	if (d7 == 1) hm12 = 0x800; else hm12 = 0x00;
	if (d6 == 1) hm11 = 0x400; else hm11 = 0x00;
	if (d5 == 1) hm10 = 0x200; else hm10 = 0x00;
	if (d4 == 1) hm9 = 0x100; else hm9 = 0x00;
	if (D == 1) hm8 = 0x080; else hm8 = 0x00;
	if (d3 == 1) hm7 = 0x040; else hm7 = 0x00;
	if (d2 == 1) hm6 = 0x020; else hm6 = 0x00;
	if (d1 == 1) hm5 = 0x010; else hm5 = 0x00;
	if (C == 1) hm4 = 0x08; else hm4 = 0x00;
	if (d0 == 1) hm3 = 0x04; else hm3 = 0x00;
	if (B == 1) hm2 = 0x02; else hm2 = 0x00;
	if (A == 1) hm1 = 0x01; else hm1 = 0x00;
	code = hm12 | hm11 | hm10 | hm9 | hm8 | hm7 | hm6 | hm5 | hm4 | hm3 | hm2 | hm1;

	return code;
}
/*hmdccode(int y)
{
	int hhm, hm8, hm7, hm6, hm5, hm4, hm3, hm2, hm1, d12, d11, d10, d9, d7, d6, d5, d4, d3, d2, d1, d0, A, B, C, D, error;
	d12 = (y >> 11) & 0x01;
	d11 = (y >> 10) & 0x01;
	d10 = (y >> 9) & 0x01;
	d9 = (y >> 8) & 0x01;
	d7 = (y >> 7) & 0x01;
	d6 = (y >> 6) & 0x01;
	d5 = (y >> 5) & 0x01;
	d4 = (y >> 4) & 0x01;
	d3 = (y >> 3) & 0x01;
	d2 = (y >> 2) & 0x01;
	d1 = (y >> 1) & 0x01;
	d0 = (y >> 0) & 0x01;
	//d12 d11 d10 d9 d8 d7 d6 d5 d4 d3 d2 d1 d0
	A = d0 ^ d2 ^ d4 ^ d6 ^ d9 ^ d11;
	B = d1 ^ d2 ^ d5 ^ d6 ^ d10 ^d11;
	C = d3 ^ d4 ^ d5 ^ d6 ^ d12;
	D = d7 ^ d9 ^ d10 ^ d11 ^ d12;
	error = 0;
	error = A * 1 + B * 2 + C * 4 + D * 8;
	if (error == 12) y = y ^ 0x800; // 对应 d12
	if (error == 11) y = y ^ 0x400; // 对应 d11
	if (error == 10) y = y ^ 0x200; // 对应 d10
	if (error == 9)  y = y ^ 0x100; // 对应 d9
	if (error == 7)  y = y ^ 0x040; // 对应 d7
	if (error == 6)  y = y ^ 0x020; // 对应 d6
	if (error == 5)  y = y ^ 0x010; // 对应 d5
	if (error == 3)  y = y ^ 0x004; // 对应 d3
	hm8 = (d12 << 7);
	hm7 = (d11 << 6);
	hm6 = (d10 << 5);
	hm5 = (d9 << 4);
	hm4 = (d6 << 3);
	hm3 = (d5 << 2);
	hm2 = (d4 << 1);
	hm1 = (d2 << 0);
	hhm = hm8 | hm7 | hm6 | hm5 | hm4 | hm3 | hm2 | hm1;
	return hhm;
}*/				//错误的留下仅作参考

hmdccode(int y)
{
	int hhm, error;
	int d1, d2, d3, d4, d5, d6, d7, d8, d9, d10, d11, d12;

	//提取当前汉明码的每一位 (1-12位)
	d1 = (y >> 0) & 0x01; // A
	d2 = (y >> 1) & 0x01; // B
	d3 = (y >> 2) & 0x01; // d0
	d4 = (y >> 3) & 0x01; // C
	d5 = (y >> 4) & 0x01; // d1
	d6 = (y >> 5) & 0x01; // d2
	d7 = (y >> 6) & 0x01; // d3
	d8 = (y >> 7) & 0x01; // D
	d9 = (y >> 8) & 0x01; // d4
	d10 = (y >> 9) & 0x01; // d5
	d11 = (y >> 10) & 0x01; // d6
	d12 = (y >> 11) & 0x01; // d7

	//重新计算校验位 (必须与 hmcode 的生成逻辑对应)
	// A = d0^d1^d3^d4^d6 -> 对应位置: 3, 5, 7, 9, 11
	// B = d0^d2^d3^d5^d6 -> 对应位置: 3, 6, 7, 10, 11
	// C = d1^d2^d3^d7    -> 对应位置: 5, 6, 7, 12
	// D = d4^d5^d6^d7    -> 对应位置: 9, 10, 11, 12

	int sA = d1 ^ d3 ^ d5 ^ d7 ^ d9 ^ d11;
	int sB = d2 ^ d3 ^ d6 ^ d7 ^ d10 ^ d11;
	int sC = d4 ^ d5 ^ d6 ^ d7 ^ d12;
	int sD = d8 ^ d9 ^ d10 ^ d11 ^ d12;

	error = sA * 1 + sB * 2 + sC * 4 + sD * 8;

	//纠错：如果 error 不为 0，翻转对应的那一位
	if (error > 0 && error <= 12) {
		y = y ^ (1 << (error - 1));
	}

	//关键修改：从修正后的 y 中按照编码时的布局提取 d7-d0
	//布局：d7(12) d6(11) d5(10) d4(9) d3(7) d2(6) d1(5) d0(3)
	int rd0 = (y >> 2) & 0x01;
	int rd1 = (y >> 4) & 0x01;
	int rd2 = (y >> 5) & 0x01;
	int rd3 = (y >> 6) & 0x01;
	int rd4 = (y >> 8) & 0x01;
	int rd5 = (y >> 9) & 0x01;
	int rd6 = (y >> 10) & 0x01;
	int rd7 = (y >> 11) & 0x01;

	hhm = (rd7 << 7) | (rd6 << 6) | (rd5 << 5) | (rd4 << 4) | (rd3 << 3) | (rd2 << 2) | (rd1 << 1) | rd0;
	return hhm;
}



 erroribt(int y, int x)
 {
	 int yy;
	if (x == 12)  yy = y ^ 0x800; //12
	if (x == 11)  yy = y ^ 0x400; //12
	if (x == 10)  yy = y ^ 0x200; //12
	if (x == 9)  yy = y ^ 0x100; //12
	if (x == 7)  yy = y ^ 0x040; //12
	if (x == 6)  yy = y ^ 0x020; //12
	if (x == 5)  yy = y ^ 0x010; //12
	if (x == 3)  yy = y ^ 0x004;
	printf("人为产生错误第 %d 经过译码后汉明码的净值=%x\n", x,yy);
	return yy;
}




main() {
	int y,hm,hmdecode,yy;
	y = rand();
	printf("输入的净值=%x\n", y);
	hm = hmcode(y);
	printf("汉明码=%x\n", hm);
	hmdecode = hmdccode(hm);
	printf("经过译码后汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 12);
	hmdecode = hmdccode(yy);
	printf("经过译码后第12位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 11);
	hmdecode = hmdccode(yy);
	printf("经过译码后第11位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 9);
	hmdecode = hmdccode(yy);
	printf("经过译码后第9位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 7);
	hmdecode = hmdccode(yy);
	printf("经过译码后第7位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 6);
	hmdecode = hmdccode(yy);
	printf("经过译码后第6位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 5);
	hmdecode = hmdccode(yy);
	printf("经过译码后第5位汉明码的净值=%x\n", hmdecode);
	yy = erroribt(hm, 3);
	hmdecode = hmdccode(yy);
	printf("经过译码后第3位汉明码的净值=%x\n", hmdecode);

}
		
