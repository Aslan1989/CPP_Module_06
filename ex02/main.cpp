/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/05 15:43:36 by aisaev            #+#    #+#             */
/*   Updated: 2026/04/05 16:05:10 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Functions.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
	std::srand(std::time(0));

	for (int i = 0; i < 10; i++)
	{
		Base* ptr = generate();

		std::cout << "Test " << i + 1 << std::endl;
		std::cout << "Pointer: ";
		identify(ptr);
		std::cout << "Reference: ";
		identify(*ptr);
		std::cout << std::endl;

		delete ptr;
	}
	return 0;
}