#pragma once


#include <iostream>
#include <fstream>
#include <numeric>
class Integer
{
public:


	Integer();
	Integer(bool sign, int units);
	Integer(int number);


	void SetSign(const bool& sign);
	void SetUnits(const int& units);



	bool GetSign()const;
	int GetUnits() const;


	bool isOdd()const;

	bool isNotOdd()const;

	bool isPlus()const;

	bool isMinus()const;
	bool isSimpleNum()const;

	int NOD(Integer other)const;

	int NOK(const Integer other)const;

	bool tryNums(const Integer& other)const;

	int ToInt();

	void StreamSerialize(std::ostream& writeStream);
	void StreamDeserialize(std::istream& readStream);
	void Serialize(std::string fileNameWrite);
	void Deserialize(std::string fileNameRead);

	friend Integer operator+(const Integer& a, const Integer& b);

	friend Integer operator-(const Integer& a, const Integer& b);

	friend Integer operator*(const Integer& a, const Integer& b);

	friend Integer operator/(const Integer& a, const Integer& b);

	friend Integer operator%(const Integer& a, const Integer& b);

	Integer& operator+=(const Integer& other);

	Integer& operator-=(const Integer& other);

	Integer& operator*=(const Integer& other);

	Integer& operator/=(const Integer& other);




	Integer operator++(int);


	Integer operator--(int);



	Integer operator++();


	Integer operator--();




	bool operator==(const Integer& other) const;
	bool operator!=(const Integer& other) const;
	bool operator<(const Integer& other) const;
	bool operator>(const Integer& other) const;
	bool operator<=(const Integer& other) const;
	bool operator>=(const Integer& other) const;
	friend std::ostream& operator<<(std::ostream& out, const Integer& other);




	Integer operator+();





	Integer operator-();








private:
	bool sign_;
	int  units_;

};