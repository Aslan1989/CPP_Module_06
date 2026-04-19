/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:32:02 by aisaev            #+#    #+#             */
/*   Updated: 2026/04/04 17:32:02 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <string>
#include <cstdlib>
#include <limits>
#include <cmath>
#include <iostream>
#include <cerrno>

class ScalarConverter
{
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter& other);
		ScalarConverter& operator=(const ScalarConverter& other);
		~ScalarConverter();

		static bool isCharLiteral(const std::string& literal);
		static bool isIntLiteral(const std::string& literal);
		static bool isDoubleLiteral(const std::string& literal);
		static bool isFloatLiteral(const std::string& literal);
		static bool isPseudoDouble(const std::string& literal);
		static bool isPseudoFloat(const std::string& literal);
		static void printFromDouble(double value);
		static void printPseudo(const std::string& literal);

	public:
		static void convert(const std::string& literal);

};
#endif