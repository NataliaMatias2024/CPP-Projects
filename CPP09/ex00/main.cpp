/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:17:11 by namatias          #+#    #+#             */
/*   Updated: 2026/12/17 23:09:03 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<iostream>
#include<string>
#include <fstream>
#include "BitcoinExchange.hpp"

int main (int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error: Usage: ./btc input.txt" << std::endl;
		return (1);
	}

	BitcoinExchange	bitcoin(argv[1]);
	int result = bitcoin.run();

	return (result);
}


