/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:11 by namatias          #+#    #+#             */
/*   Updated: 2026/12/13 12:37:48 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<iostream>
#include<string>
#include <fstream>
#include <cstring>
#include "BitcoinExchange.cpp"

int main (int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error: Usage: ./btc input.txt" << std::endl;
	}
	else
	{
		std::ifstream input;
		input.open(argv[1], std::ios::in);
		if (!input.is_open())
		{
			std::cerr << "File couldn't be opened. Verify permissions!"
						<< std::endl;
		}
		std::cout << "Arquivo recebido " << argv[1] << std::endl;
		std::cout << "Teste finalizado!!" << std::endl;
		input.close();
	}
	return (0);
}


