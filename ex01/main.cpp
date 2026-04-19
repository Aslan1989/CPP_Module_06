/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/05 15:29:25 by aisaev            #+#    #+#             */
/*   Updated: 2026/04/05 15:37:20 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"

/*
The goal of this exercise is to understand how a pointer can be converted to an integer type
and back without losing the address. uintptr_t is used because it is an integer type large enough to store a pointer.
The Serializer class only has static methods because it is a utility class and does not need to be instantiated.
This is not real serialization of object data, it is only serialization of the pointer value.
*/
int main()
{
	Data data;
	data.id = 42;
	data.name = "hello";

	Data* original = &data;

	uintptr_t raw = Serializer::serialize(original);
	Data* restored = Serializer::deserialize(raw);

	std::cout << "Original pointer: " << original << std::endl;
	std::cout << "Serialized value: " << raw << std::endl;
	std::cout << "Restored pointer: " << restored << std::endl;

	std::cout << "Restored data id: " << restored->id << std::endl;
	std::cout << "Restored data name: " << restored->name << std::endl;

	if (original == restored)
		std::cout << "Success: Pointers are equal" << std::endl;
	else
		std::cout << "Error: Pointers are NOT equal" << std::endl;

	return 0;
}