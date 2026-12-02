/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaooli2 <joaooli2@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:01:04 by joaooli2          #+#    #+#             */
/*   Updated: 2026/12/02 16:58:36 by joaooli2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* #include 

char *get_next_line(int fd);
 */

#include "stdio.h"
#include <fcntl.h>

int main()
{
	int fd;

	fd = open("file.txt", O_RDONLY);
	printf("%i", fd);
}