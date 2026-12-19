/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:40:56 by namatias          #+#    #+#             */
/*   Updated: 2026/12/19 00:07:40 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <iostream>

int	main(int argc, char **argv)
{

	if (argc != 2 || argv[1][0] == '\0')
		std::cerr << "Usage: ./RPN \"<Reverse Polish notation expression>\"" << std::endl;
	else
	{
		RPN math;
		return (math.run(argv[1]));
	}
	return (1);
}