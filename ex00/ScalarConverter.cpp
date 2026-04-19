/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:31:49 by aisaev            #+#    #+#             */
/*   Updated: 2026/04/04 17:31:49 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& other)
{
	(void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other)
{
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {}

bool ScalarConverter::isIntLiteral(const std::string& literal)
{
	std::size_t i = 0;

	if (literal.empty())
		return false;
	if (literal[i] == '+' || literal[i] == '-')
	{
		i++;
		if (i == literal.length())
			return false;
	}
	while (i < literal.length())
	{
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			return false;
		i++;	
	}
	return true;
}

bool ScalarConverter::isDoubleLiteral(const std::string& literal)
{
	std::size_t i = 0;
	bool hasDot = false;
	bool hasDigitBeforeDot = false;
	bool hasDigitAfterDot = false;

	if (literal.empty())
		return false;
	if (literal[i] == '+' || literal[i] == '-')
	{
		i++;
		if (i == literal.length())
			return false;
	}
	while (i < literal.length())
	{
		if (std::isdigit(static_cast<unsigned char>(literal[i])))
		{
			if(!hasDot)
				hasDigitBeforeDot = true;
			else
				hasDigitAfterDot = true;	
		}
		else if (literal[i] == '.')
		{
			if(hasDot)
				return false;
			hasDot = true;	
		}
		else
			return false;
		i++;	
	}
	return hasDot && hasDigitBeforeDot && hasDigitAfterDot;
}

bool ScalarConverter::isFloatLiteral(const std::string& literal)
{
	std::size_t i = 0;
	bool hasDot = false;
	bool hasDigitBeforeDot = false;
	bool hasDigitAfterDot = false;

	if (literal.length() < 2 || literal.back() != 'f')
		return false;
	if (literal[i] == '+' || literal[i] == '-')
	{
		i++;
		if (i >= literal.length() - 1)
			return false;
	}
	while (i < literal.length() - 1)
	{
		if (std::isdigit(static_cast<unsigned char>(literal[i])))
		{
			if(!hasDot)
				hasDigitBeforeDot = true;
			else
				hasDigitAfterDot = true;	
		}
		else if (literal[i] == '.')
		{
			if(hasDot)
				return false;
			hasDot = true;	
		}
		else
			return false;
		i++;	
	}
	return hasDot && hasDigitBeforeDot && hasDigitAfterDot;
}

bool ScalarConverter::isCharLiteral(const std::string& literal)
{
	return (literal.length() == 1
		&& std::isprint(static_cast<unsigned char>(literal[0]))
		&& !std::isdigit(static_cast<unsigned char>(literal[0])));
}

bool ScalarConverter::isPseudoDouble(const std::string& literal)
{
	return (literal == "nan" ||
			literal == "+inf" ||
			literal == "-inf" ||
			literal == "inf");
}

bool ScalarConverter::isPseudoFloat(const std::string& literal)
{
	return (literal == "nanf" ||
			literal == "+inff" ||
			literal == "-inff" ||
			literal == "inff");
}

void ScalarConverter::printPseudo(const std::string& literal)
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;

	if (literal == "nan" || literal == "nanf")
	{
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
	}
	else if (literal == "+inf" || literal == "+inff" || literal == "inf" || literal == "inff")
	{
		std::cout << "float: +inff" << std::endl;
		std::cout << "double: +inf" << std::endl;
	}
	else if (literal == "-inf" || literal == "-inff")
	{
		std::cout << "float: -inff" << std::endl;
		std::cout << "double: -inf" << std::endl;
	}
}

void ScalarConverter::printFromDouble(double value)
{
	//char
	if (std::isnan(value) || std::isinf(value) || std::floor(value) != value || value < 0 || value > 127)
	std::cout << "char: impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(value)))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(value) << "'" << std::endl;
	//int
	if (std::isnan(value) || std::isinf(value) || std::floor(value) != value ||
		value < std::numeric_limits<int>::min() ||
		value > std::numeric_limits<int>::max())
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(value) << std::endl;
	// float
	if (std::isnan(value) || std::isinf(value))
	{
		std::cout << "float: " << static_cast<float>(value) << "f" << std::endl;
	}
	else if (value > std::numeric_limits<float>::max() ||
			value < -std::numeric_limits<float>::max())
	{
		std::cout << "float: impossible" << std::endl;
	}
	else
	{
		std::cout << "float: " << static_cast<float>(value);
		if (std::floor(value) == value)
			std::cout << ".0";
		std::cout << "f" << std::endl;
	}
	//double
	std::cout << "double: " << value;
	if (!std::isnan(value) && !std::isinf(value) && std::floor(value) == value)
		std::cout << ".0";
	std::cout << std::endl;
}
void ScalarConverter::convert(const std::string& literal)
{
	double value;
	if (isPseudoFloat(literal) || isPseudoDouble(literal))
	{
		printPseudo(literal);
		return;
	}
	else if (isCharLiteral(literal))
		value = static_cast<double>(literal[0]);
	else if (isIntLiteral(literal))
	{
		errno = 0;
		long tmp = std::strtol(literal.c_str(), NULL, 10);

		if (errno == ERANGE)
		{
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			return;
		}
		value = static_cast<double>(tmp);
	}
	else if (isFloatLiteral(literal))
		value = std::strtod(literal.c_str(), NULL);
	else if (isDoubleLiteral(literal))
		value = std::strtod(literal.c_str(), NULL);
	else
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}
	printFromDouble(value);
}

