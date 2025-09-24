#include <iostream>
#include<thread>
#include<functional>
#include<chrono>
#include<cstdlib>
#include<future>
#include<string>
#include<vector>
#include<set>
//security define
#define AES_SECURITY 128
#define MR_PAIRING_SSP
#define NUM 5
#include "pairing_1.h"

using namespace std;
extern "C"
{
#include "miracl.h"
#include "mirdef.h"

}


class  sysParameters {
public:
	G1 P;
	Big order;
	G1 ReceiverPublicKey;
	Big hash;
	//PFC pfc;
	
};

class  sysParameters2 {
public:
	G1 P;
	Big order;
	Big n;
	G1 T;
	G1 PPK;
	G1 Ppub;
	Big Sum;
	Big d;
	Big u;
	//PFC pfc;

};

class  ResysParameters {
public:
	G1 A1;
	G1 A2;
	G1 A3;
	G1 A4;

};


class KEncryption
{
public:
	G1 C1;
	G1 C2;
};

class Trapdoor
{
public:
	GT T1;
	G1 T2;
	G1 T3;
};

// sysParameters rr ;


void Sender1(std::promise<sysParameters2>& promiseobj1,sysParameters * p, KEncryption* Ciphertext) {
	cout<<"i am sender"<<endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	PFC pfc(AES_SECURITY);
	Big order = pfc.order();
	miracl *mip = get_mip();
	Big d, ri,x,s,u_temp,u,n,USER,r1,Key[3],Sum,hw,k;
	G1  P,T,PPK, Ppub;
	
	//发送者确定的生成元
	//pfc.random(P);
	P = p->P;
	//发送者秘密值
	pfc.random(d);
	//用户自行计算的部分公钥
	PPK = pfc.mult(P, d);

	pfc.random(ri);
	//计算部分公钥
	T = pfc.mult(P,ri);


	//KGC主密钥
	pfc.random(s);
	//KGC主公钥
	Ppub = pfc.mult(P, s);

	//if (T == pfc.mult(P, temp1)) {
	//	cout << "Public key is equal" << endl;
	//}
	//计算用户部分私钥
	string name = "用户1号";
	USER = from_binary(name.size(), (char*)name.c_str());
	pfc.start_hash();
	pfc.add_to_hash(USER);
	pfc.add_to_hash(T);
	n = pfc.finish_hash_to_group();
	//这里存在疑惑，关于%操作符的使用
	Big q = s * n;
	u_temp = ri + s*n;
	u = u_temp % order;
	//G1 TT = pfc.mult(Ppub, n);
	if ((PPK+T+ pfc.mult(Ppub, n))== (PPK+pfc.mult(P, u))) {
		cout << "Public key is equal" << endl;
	}
	//if (pfc.mult(P, u_temp) == pfc.mult(P, u)) {
	//	cout << "mod is ok" << endl;
	//}
	//if ((pfc.mult(P,temp1)+pfc.mult(Ppub, n)) == (pfc.mult(P, s*n)+ pfc.mult(P, temp1))) {
	//	cout << "Public key is equal" << endl;
	//}

	//if (PPK + T + pfc.mult(Ppub, n) == pfc.mult(P, d + u_temp)) {
	//	cout << "Public key is equal" << endl;
	//}

	//处理数据与加密数据
	pfc.random(r1);
	// string keywords[3] = { "姓名","血压" };
	string keywords[3] = { "文件","测试" };
	int i = 0;
	for (auto str : keywords) {
		Key[i] = from_binary(str.size(), (char*)str.c_str());
		Sum += Key[i];
		++i;
	}

	pfc.start_hash();
	pfc.add_to_hash(Sum);
	pfc.add_to_hash(T);
	pfc.add_to_hash(PPK);
	pfc.add_to_hash(p->ReceiverPublicKey);
	hw = pfc.finish_hash_to_group();
	k = modmult(r1, d + u, order);
	Ciphertext->C1 = pfc.mult(p->ReceiverPublicKey,k) + pfc.mult(p->P, k*hw);
	Ciphertext->C2 = pfc.mult(p->P, r1);
	//准备数据返回给接收者，包括系统参数和发送方公钥
	sysParameters2 rr;
	rr.P = P;
	rr.order = order;
	rr.T = T;
	rr.PPK = PPK;
	rr.n = n;
	rr.Ppub = Ppub;
	rr.Sum = Sum;
	rr.d = d;
	rr.u = u;
	promiseobj1.set_value(rr);
	std::cout << "finish setup" << endl;
	for (;;) {
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	}
}

//---------------------------------------------多关键词--------------------------------------------------------------

int main()
{
	PFC pfc(AES_SECURITY);
	Big order = pfc.order();
	miracl *mip = get_mip();
	Big a, b, c,d,temp,x,Key[3],Sum,r2,hw;
	G1 A1, A2,A3,A4,P,RPK,W;
	G1 T1,T2;
	cout << sizeof(G1) << endl;
	//pki环境用户私钥
	pfc.random(x);
	//PKI环境循环群生成元
	pfc.random(P);
	//PKI环境下用户公钥
	RPK = pfc.mult(P, x);
	Big temp1, temp2, temp3, temp4, temp5, temp6;
	pfc.random(temp1);
	pfc.random(temp2);
	temp3 = 1 / temp1;
	temp4 = 1 / temp2;
	temp5 = temp3 + temp4;
	temp6 = (temp1 + temp2) / (temp1 * temp2);
	if (temp5 == temp6) {
		cout << "YYYYY" << endl;
	}

	//通过堆上new内存将接收者的相关数据传递给子线程（发送者线程），用于关键词密文的生成。
	KEncryption *Ciphertext = new KEncryption();

	sysParameters *RP = new sysParameters();
	RP->order = order;
	RP->P = P;
	RP->ReceiverPublicKey = RPK;
	//pfc.start_hash();
	//pfc.add_to_hash(RPK);
	//RP->hash = pfc.finish_hash_to_group();
	//promiseobj用于接收者线程获取发送者线程的相关数据用于关键词陷门的生成。
	std::promise<sysParameters2> promiseObj1;
	std::future<sysParameters2>futureObj1 = promiseObj1.get_future();
	std::thread t(Sender1, std::ref(promiseObj1),RP,Ciphertext);
	sysParameters2 R1 = futureObj1.get();
	//关键代码，如果线程join子线程会被分离并销毁，子线程数据全部消失主线程无法获得
	t.detach();
	//t.join();

	//子线程分离，保证数据能够获取，不加也行，因为future的get方法会阻塞主线程，保证异步结果准确性
	std::this_thread::sleep_for(std::chrono::milliseconds(5000));


	//string keywords[3] = { "姓名","年级","专业" };
	//int i = 0;
	//for (auto str : keywords) {
	//	Key[i] = from_binary(str.size(), (char*)str.c_str());
	//	Sum += Key[i];
	//	++i;
	//}
	vector<string>words(NUM,"");
	int num;
	std::cout << "请输入关键词个数" << std::endl;
	std::cin >> num;
	for (int i = 0; i < num; ++i) {
		string temp;
		std::cin >> temp;
		words[i] = temp;
	}

	int i = 1;
	for (auto str : words) {
		Key[i] = from_binary(str.size(), (char*)str.c_str());
		Sum += Key[i];
		++i;
		if (i >num) break;
	}
	//if (Sum == R1.Sum) {
	//	cout << "words" << endl;
	//}关键词是一样的
	pfc.random(r2);
	pfc.start_hash();
	pfc.add_to_hash(Sum);
	pfc.add_to_hash(R1.T);
	pfc.add_to_hash(R1.PPK);
	pfc.add_to_hash(RPK);
	hw = pfc.finish_hash_to_group();
	W = R1.PPK + R1.T + pfc.mult(R1.Ppub, R1.n);
	T1 = pfc.mult(W, r2*(x + hw));
	T2 = pfc.mult(R1.P, r2);

	//if (R1.order == order) {
	//	cout << "order is equal" << endl;
	//}
	//if (W == pfc.mult(R1.P,( R1.d + R1.u))) {
	//	cout<<"Public key is equal"<<endl;
	//}

	if (pfc.pairing(T1, Ciphertext->C2) == pfc.pairing(T2, Ciphertext->C1)) {
		cout << "密文搜索成功，将为你返回共享数据C3" << endl;
		cout << sizeof(G1) << endl;
		cout << sizeof(pfc.pairing(T1, Ciphertext->C2)) << endl;
	}
	else {
		cout << "未找到相关密文···" << endl;
	}
	return 0;
}

////----------------------------------------------多用户-----------------------------------------------------------------
//int main()
//{
//	PFC pfc(AES_SECURITY);
//	Big order = pfc.order();
//	miracl *mip = get_mip();
//	Big  temp, x, Key, r2, hw,ri,USER,s,n,u,u_temp,k,r1,d;
//	G1  P, RPK,PPK,T,Ppub,ttemp,Hw,Ctemp1,Ctemp2,U;
//	G1  T2,Ttemp1;
//	GT T1;
//	cout << sizeof(G1) << endl;
//	//pki环境用户私钥
//	pfc.random(x);
//	//PKI环境循环群生成元
//	pfc.random(P);
//	//PKI环境下用户公钥
//	RPK = pfc.mult(P, x);
//	Big temp1, temp2, temp3, temp4, temp5, temp6;
//	uint16_t thresh = 3;
//	//文件和用户属性模拟数据
//	set<string>File1 = { "软件学院","网络空间安全","研一","研二" };
//	set<string>User1 = { "软件学院","网络空间安全","研一" };
//	set<string>User2 = { "软件学院","电子信息","研一" };
//	//----------------------------------------求逆元测试-------------------------------
//	//temp2=inverse(x,order);
//
//	//GT GTtemp1, GTtemp2, GTtemp3, GTtemp4;
//	//GTtemp1 = pfc.pairing(P, P);
//	//Ttemp1 = pfc.mult(P, x);
//	//GTtemp2 = pfc.pairing(P, Ttemp1);
//	//if (GTtemp1 == pfc.power(GTtemp2, temp2)) {
//	//	std::cout << "y111" << std::endl;
//	//}
//
//	//----------------------------------------------------------------------------------
//
//	//KGC主密钥
//	pfc.random(s);
//	//KGC主公钥
//	Ppub = pfc.mult(P, s);
//
//
//
//
//
//	//发送者秘密值
//	pfc.random(d);
//	//用户自行计算的部分公钥
//	PPK = pfc.mult(P, d);
//
//	pfc.random(ri);
//	//计算部分公钥
//	T = pfc.mult(P, ri);
//
//	//计算用户部分私钥
//	string name = "用户1号";
//	USER = from_binary(name.size(), (char*)name.c_str());
//	pfc.start_hash();
//	pfc.add_to_hash(USER);
//	pfc.add_to_hash(T);
//	n = pfc.finish_hash_to_group();
//
//	Big q = s * n;
//	u_temp = ri + s * n;
//	u = u_temp % order;
//	//G1 TT = pfc.mult(Ppub, n);
//	if ((PPK + T + pfc.mult(Ppub, n)) == (PPK + pfc.mult(P, u))) {
//		cout << "Public key is equal" << endl;
//	}
//
//
//	string word;
//	std::cout << "请输入关键词" << std::endl;
//	std::cin >> word;
//
//
//	pfc.hash_and_map(Hw, (char*)(word.c_str()));
//
//
//
//
//	ttemp = pfc.mult(RPK, (d + u));
//	pfc.start_hash();
//	pfc.add_to_hash(ttemp);
//	k = pfc.finish_hash_to_group();
//	pfc.random(r1);
//
//	Ctemp1 = pfc.mult(Hw, k);
//	Ctemp2 = pfc.mult(RPK, ((d + u)*r1));
//
//	KEncryption Ciphertext;
//	Ciphertext.C1 = Ctemp1 + Ctemp2;
//	Ciphertext.C2 = pfc.mult(P, r1);
//
//
//
//
//	string word2;
//	std::cout << "请输入关键词" << std::endl;
//	std::cin >> word2;
//
//
//	pfc.hash_and_map(Hw, (char*)(word2.c_str()));
//	pfc.random(r2);
//	U = PPK + T + pfc.mult(Ppub, n);
//	Trapdoor trapdoor;
//	//G1 Ttemp1;
//	Ttemp1 = pfc.mult(Hw, r2);
//	trapdoor.T1 = pfc.pairing(Ttemp1, RPK);
//	trapdoor.T2 = pfc.mult(P, r2);
//	trapdoor.T3 = pfc.mult(U, r2);
////---------------------------------------------------用set容器存储文件和用户属性来模拟访问控制功能--------------------------
//	//User1有权访问
//	//User2无权访问
//	//在下列循环中切换容器即可模拟两种情况
//	int count = 0;
//	for (auto att : User1) {
//		if (File1.count(att)) {
//			count++;
//		}
//	}
//	if (count != thresh) {
//		std::cout << "您无权访问" << endl;
//		return 0;
//	}
////----------------------------------------------------------------------------------------------------------------------------
//	temp1 = inverse(x, order);
//	temp = k * temp1;
//
//	GT GTtemp1, GTtemp2, GTtemp3, GTtemp4;
//	GTtemp1 = pfc.pairing(Ciphertext.C1, trapdoor.T2);
//	GTtemp2 = pfc.power(trapdoor.T1, temp);
//	GTtemp3 = pfc.pairing(Ciphertext.C2, trapdoor.T3);
//	GTtemp4 = pfc.power(GTtemp3, x);
//	if (GTtemp1==(GTtemp2*GTtemp4)) {
//		cout << "密文搜索成功，将为你返回共享数据C3" << endl;
//		
//	}
//	else {
//		cout << "未找到相关密文......" << endl;
//	}
//	return 0;
//}