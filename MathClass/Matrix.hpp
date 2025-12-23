#pragma once
#ifndef MATRIX_HPP
#define MATRIX_HPP
#include<iostream>
#include<type_traits>
#include<numeric>
#include<initializer_list>
template<typename Type, unsigned long long Coll, unsigned long long Row>

class Matrix
{
public:

	unsigned long long rows() const { return Row; }
	unsigned long long columns() const { return Coll; }

	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix operator+(const Matrix<Type, Coll, Row>& lso, const Matrix < Type, Coll1, Row1 >& rso)
	{
		if (lso.columns() == rso.columns() && lso.rows() == rso.rows())
		{
			Matrix<Type, Coll, Row> res;
			for (unsigned long long i = 0; i < lso.rows(); i++)
			{
				for (unsigned long long j = 0; j < lso.columns(); j++)
				{
					res(i, j) = lso(i, j) + rso(i, j);
				}
			}
			return res;
		}


	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix operator-(const Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{
		if (lso.columns() == rso.columns() && lso.rows() == rso.rows())
		{
			Matrix<Type, Coll, Row> res;
			for (unsigned long long i = 0; i < Row; i++)
			{
				for (unsigned long long j = 0; j < Coll; j++)
				{
					res[i][j] = lso[i][j] - rso[i][j];
				}
			}
			return res;
		}

	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix operator*(const Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{
		if (lso.columns() != rso.rows() || lso.columns() != rso.columns())
		{
			throw std::exception("Óìíîæåíèå íåâîçìîæíî");
		}
		Matrix<Type, Coll, Row>res;

		for (unsigned long long i = 0; i < lso.rows(); ++i) {
			for (unsigned long long j = 0; j < rso.columns(); ++j) {
				for (unsigned long long k = 0; k < lso.columns(); ++k) {
					res(i, j) += lso(i, k) * rso(k, j);
				}
			}
		}

		return res;


	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix operator/(const Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso) {
		if ((lso.columns() != lso.rows()) || (rso.columns() != rso.rows())) {
			throw std::invalid_argument("Ìàòðèöû äîëæíû áûòü êâàäðàòíûìè!");
		}

		return lso * rso.inverse();
	}



	Type determinant() const {
		static_assert(Coll == Row, "Determinant is only defined for square matrices");
		if constexpr (Coll == 1) {
			return data_[0][0];
		}
		else {
			Type det = 0;
			for (size_t col = 0; col < Coll; ++col) {
				Matrix<Type, Coll - 1, Row - 1> minor;
				for (size_t i = 1; i < Coll; ++i) {
					size_t minor_col = 0;
					for (size_t j = 0; j < Row; ++j) {
						if (j == col) continue;
						minor[i - 1][minor_col++] = data_[i][j];
					}
				}
				Type sign = (col % 2 == 0) ? 1 : -1;
				det += data_[0][col] * sign * minor.determinant();
			}
			return det;
		}
	}


	Matrix<Type, Coll, Row> inverse() const {
		static_assert(Coll == Row, "Inverse is only defined for square matrices");
		Type det = determinant();
		if (det == 0) {
			throw std::runtime_error("Matrix is singular (determinant = 0), cannot compute inverse");
		}

		Matrix<Type, Coll, Row> inv;
		if constexpr (Coll == 1) {
			inv[0][0] = Type(1) / data_[0][0];
		}
		else {
			Matrix<Type, Coll, Row> adjugate;
			for (size_t i = 0; i < Coll; ++i) {
				for (size_t j = 0; j < Row; ++j) {
					Matrix<Type, Coll - 1, Row - 1> minor;
					size_t minor_row = 0;
					for (size_t k = 0; k < Coll; ++k) {
						if (k == i) continue;
						size_t minor_col = 0;
						for (size_t l = 0; l < Row; ++l) {
							if (l == j) continue;
							minor[minor_row][minor_col++] = data_[k][l];
						}
						minor_row++;
					}
					Type sign = ((i + j) % 2 == 0) ? 1 : -1;
					adjugate[j][i] = sign * minor.determinant();
				}
			}

			for (size_t i = 0; i < Coll; ++i) {
				for (size_t j = 0; j < Row; ++j) {
					inv[i][j] = adjugate[i][j] / det;
				}
			}
		}
		return inv;
	}



	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix& operator+=(Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{
		return lso = lso + rso;

	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix& operator-=(Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{
		return lso = lso - rso;
	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix& operator*=(Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{
		return lso = lso * rso;
	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend const Matrix& operator/=(Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso)
	{

	}
	Type& operator()(unsigned long long i, unsigned long long j) {
		return data_[i][j];
	}



	template<unsigned long long Coll1, unsigned long long Row1>
	friend bool operator==(const Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso) {
		if (lso.columns() == rso.columns() && lso.rows() == rso.rows()) {
			for (unsigned long long i = 0; i < lso.columns(); i++) {
				for (unsigned long long j{}; j < lso.rows(); j++) {
					if (lso[i][j] != rso[i][j]) {
						return false;
					}
				}
			}
			return true;
		}
		return false;
	}
	template<unsigned long long Coll1, unsigned long long Row1>
	friend bool operator!=(const Matrix<Type, Coll, Row>& lso, const Matrix<Type, Coll1, Row1>& rso) {
		return !(lso == rso);
	}
	const Type& operator()(unsigned long long i, unsigned long long j) const {
		return data_[i][j];
	}
	Type* operator[](unsigned long long i) {
		if (i >= Coll) {
			throw std::out_of_range("Row index out of range");
		}
		return data_[i];
	}


	const Type* operator[](unsigned long long i) const {
		if (i >= Coll) {
			throw std::out_of_range("Row index out of range");
		}
		return data_[i];
	}

	const Type& at(unsigned long long i, unsigned long long j) const {
		if (i >= Coll || j >= Row) {
			throw std::out_of_range("Index out of range");
		}
		return data_[i][j];
	}
	Type& at(unsigned long long i, unsigned long long j) {
		if (i >= Coll || j >= Row) {
			throw std::out_of_range("Index out of range");
		}
		return data_[i][j];
	}

	friend std::ostream& operator<<(std::ostream& outs, const Matrix& rso)
	{
		for (int i = 0; i < Row; i++)
		{
			for (int j = 0; j < Coll; j++)
			{
				outs << rso[i][j] << " ";
			}
			outs << "\n";
		}
		return outs;
	}
	/*friend std::istream& operator>>(std::osream& ins, const Matrix& rso)
	{

	}*/
private:
	Type data_[Coll][Row];


};
namespace std {
	template<typename Type, unsigned long long Coll, unsigned long long Row>
	struct hash<Matrix<Type, Coll, Row>> {
		size_t operator()(const Matrix<Type, Coll, Row>& obj) const {
			size_t result = 0;
			for (unsigned long long i = 0; i < obj.rows(); ++i) {
				for (unsigned long long j = 0; j < obj.columns(); ++j) {
					result = (result << 1) ^ std::hash<Type>()(obj[i, j]);
				}
			}
			return result;
		}
	};
}
#endif // !MATRIX_HPP