/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcoga2 <marcoga2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 11:02:09 by jrollon-          #+#    #+#             */
/*   Updated: 2025/09/30 14:07:02 by marcoga2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "get_next_line.h"

void	check_line(char *line, char *next_line, t_map *map, size_t columns)
{
	size_t	i;

	i = 0;
	map->lines++;
	while (line[i])
	{
		if (!ft_strchr(VALID_MAP_CHARS, line[i]))
		{
			if (line[i] != ' ')
				map->no_valid_char = 1;
		}
		i++;
	}
	if (map->lines != 1 && next_line != NULL)
		check_internal_lines(line, map, columns, map->lines);
}

static int	process_map_line(char *line, int *i, int *is_first_char, t_map *map)
{
	if (line[*i] == 'N' && line[*i + 1] == 'O' && *is_first_char)
		return (save_texture_in(&(line[*i + 2]), &(map->no_tex), i), 1);
	else if (line[*i] == 'S' && line[*i + 1] == 'O' && *is_first_char)
		return (save_texture_in(&(line[*i + 2]), &(map->so_tex), i), 1);
	else if (line[*i] == 'W' && line[*i + 1] == 'E' && *is_first_char)
		return (save_texture_in(&(line[*i + 2]), &(map->we_tex), i), 1);
	else if (line[*i] == 'E' && line[*i + 1] == 'A' && *is_first_char)
		return (save_texture_in(&(line[*i + 2]), &(map->ea_tex), i), 1);
	else if (line[*i] == 'F' && *is_first_char)
		return (save_color_in(&(line[*i + 1]), &(map->floor_color), i), 1);
	else if (line[*i] == 'C' && *is_first_char)
		return (save_color_in(&(line[*i + 1]), &(map->sky_color), i), 1);
	else if (!ft_isspace(line[*i]))
		*is_first_char = 0;
	return (0);
}

char	*jump_to_map(int fd, char *line, t_map *map, int i)
{
	int	is_first_char;
	int	goodline;

	is_first_char = 1;
	goodline = 0;
	map->usefull_lines = 0;
	while (line != NULL && contains_invalid_char(line, VALID_MAP_CHARS))
	{
		if (line[++i] == '\0')
		{
			if (goodline)
				map->usefull_lines++;
			if (!isonlyspace(line) && goodline == 0)
				return (free(line), map->useless_line = 1, NULL);
			i = free_and_get_line(&is_first_char, &line, fd);
			goodline = 0;
		}
		if (!line)
			return (NULL);
		goodline += process_map_line(line, &i, &is_first_char, map);
	}
	if (map->usefull_lines != 6)
		return (free(line), map->useless_line = 1, NULL);
	return (line);
}

void	check_map(t_map *map)
{
	size_t	i;
	size_t	len;

	i = 0;
	map->lines = 0;
	map->columns = 0;
	while (map->map[i])
	{
		len = ft_strlen(map->map[i]);
		if (map->columns < len)
			map->columns = len;
		check_line(map->map[i], map->map[i + 1], map, map->columns);
		i++;
	}
}

void print_map(const t_map *m)
{
    printf("===== t_map Structure =====\n");
    printf("Map dimensions: %zu columns x %zu lines\n", m->columns, m->lines);
    printf("Player count: %d\n", m->num_p);
    printf("Player Position: (%.2f, %.2f)\n", m->p_x, m->p_y);
    printf("Player Direction: (%.2f, %.2f)\n", m->dir_x, m->dir_y);
    printf("Camera Plane: (%.2f, %.2f)\n", m->plane_x, m->plane_y);
    printf("Wall count: %d\n", m->num_walls);
    printf("Rectangle error: %d\n", m->no_rectangle);
    printf("Invalid char error: %d\n", m->no_valid_char);
    printf("Textures:\n");
    printf("  NO: %s\n", m->no_tex ? m->no_tex : "(null)");
    printf("  WE: %s\n", m->we_tex ? m->we_tex : "(null)");
    printf("  EA: %s\n", m->ea_tex ? m->ea_tex : "(null)");
    printf("  SO: %s\n", m->so_tex ? m->so_tex : "(null)");
    printf("Sky color: %d\n", m->sky_color);
    printf("Floor color: %d\n", m->floor_color);
    printf("Minimap center: %d\n", m->minicenter);
    printf("Minimap position: (%d, %d)\n", m->minix, m->miniy);
    printf("Useless lines: %d\n", m->useless_line);
    printf("Usefull lines: %d\n", m->usefull_lines);

    printf("\nMap layout:\n");
    if (m->map)
    {
        for (size_t i = 0; i < m->lines; ++i)
        {
            printf("  %s\n", m->map[i]);
        }
    }
    else
    {
        printf("  (null)\n");
    }
    printf("==========================\n");
}

t_map	*process_map(char *map_dir)
{
	t_map	*map;

	map = (t_map *)ft_calloc(1, sizeof(t_map));
	if (!map)
		return (NULL);
	load_map(map, map_dir);
	check_map(map);
	if (check_map_errors(map) || map->lines == 0)
		return (free_map(map, 1), NULL);
	if (!map->map)
		return (free(map), NULL);
	if (!floodfill(map->p_y, map->p_x, map->map))
	{
		printf("Error\nMap not fully surrounded by walls\n");
		return (free_map(map, 1), NULL);
	}
	free_map(map, 0);
	load_map(map, map_dir);
	if (!map->map)
		return (free(map), NULL);
	zerify_map(map);
	squarify_map(map->lines, map);

	print_map(map);
	return (map);
}

int	free_and_get_line(int *is_first_char, char **line, int fd)
{
	free(*line);
	*line = get_next_line(fd);
	*is_first_char = 1;
	return (0);
}

void	init_textures(t_map *map)
{
	map->no_tex = NULL;
	map->ea_tex = NULL;
	map->we_tex = NULL;
	map->so_tex = NULL;
	map->floor_color = -1;
	map->sky_color = -1;
}

void	load_lines(int fd, char *line, t_map *map)
{
	size_t	i;

	i = 0;
	init_textures(map);
	line = jump_to_map(fd, line, map, -1);
	map->columns = 0;
	while (line)
	{
		map->map[i] = line;
		if (map->columns < ft_strlen(map->map[i]))
			map->columns = ft_strlen(map->map[i]);
		i++;
		line = get_next_line(fd);
		if (!line && i < map->lines)
		{
			free_2d_array(map->map, i);
			map->map = NULL;
			return ;
		}
	}
	map->map[i] = NULL;
}

int	how_many_lines(char *map_dir)
{
	char	*line;
	int		cols;
	int		fd;

	cols = 0;
	fd = open(map_dir, O_RDONLY);
	if (fd == -1)
		return (write(1, "Error loading map\n", 18));
	line = get_next_line(fd);
	while (line != NULL)
	{
		cols++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (cols);
}

void	load_map(t_map *map, char *map_dir)
{
	char	*line;
	int		fd;

	fd = open(map_dir, O_RDONLY);
	if (fd == -1)
	{
		printf("Error\nError loading map\n");
		return ;
	}
	line = get_next_line(fd);
	if (!line)
	{
		close(fd);
		return ;
	}
	map->map = (char **)ft_calloc(how_many_lines(map_dir) + 1, sizeof(char *));
	if (!map->map)
	{
		free(line);
		close(fd);
		return ;
	}
	load_lines(fd, line, map);
	close(fd);
}

int	issafe(int x, int y, char **arr)
{
	if (x < 0 || y < 0)
		return (0);
	if (!arr[x])
		return (0);
	if (arr[x][y] == '\0' || arr[x][y] == ' ')
		return (0);
	return (1);
}

int	floodfill(int x, int y, char **arr)
{
	int	up;
	int	down;
	int	left;
	int	right;

	if (!issafe(x, y, arr))
		return (0);
	if (arr[x][y] == '1' || arr[x][y] == 'V')
		return (1);
	arr[x][y] = 'V';
	up = floodfill(x, y - 1, arr);
	down = floodfill(x, y + 1, arr);
	left = floodfill(x - 1, y, arr);
	right = floodfill(x + 1, y, arr);
	return (up && down && left && right);
}

int	check_map_errors(t_map *map)
{
	int	error;

	error = 0;
	if (map->useless_line)
		return (printf("Error\nThere is weird input in the map file\n"));
	if (map->no_tex == NULL || map->ea_tex == NULL
		|| map->so_tex == NULL || map->we_tex == NULL)
		error = printf("Error\nNeed to specify textures in .cub file\n");
	if (map->floor_color == -1 || map->sky_color == -1)
		error = printf("Error\nSky/floor color not formated correctly\n");
	if (map->num_p != 1)
		error = printf("Error\nThere is %d char start position, \
it must be 1\n", map->num_p);
	if (map->no_valid_char)
		error = printf("Error\nThere is at least \
one invalid char in the map\n");
	if (error < 0)
		return (1);
	return (error);
}

void	zerify_map(t_map *map)
{
	size_t	j;
	size_t	i;

	j = 0;
	while (j < map->lines)
	{
		i = 0;
		while (map->map[j][i])
		{
			if (map->map[j][i] == ' ')
				map->map[j][i] = 'o';
			i++;
		}
		j++;
	}
}

int	isonlyspace(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (!ft_isspace(s[i]) && s[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

void	init_looking_direction(t_map *map, char c)
{
	double	fov_factor;

	map->dir_x = 0;
	map->dir_y = 0;
	map->plane_x = 0;
	map->plane_y = 0;
	fov_factor = tan((FOV * PI / 180.0) / 2);
	if (c == 'N')
		map->dir_y = -1;
	else if (c == 'S')
		map->dir_y = 1;
	else if (c == 'E')
		map->dir_x = 1;
	else if (c == 'W')
		map->dir_x = -1;
	map->plane_x = -map->dir_y * fov_factor;
	map->plane_y = map->dir_x * fov_factor;
}

/*
** frees bidimensional array
*/
void	free_2d_array(char **arr, size_t size)
{
	size_t	i;

	i = 0;
	if (!arr)
		return ;
	while (i < size)
	{
		free(arr[i]);
		arr[i] = NULL;
		i++;
	}
	free(arr);
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

int	blank_line(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (!ft_isspace(s[i]))
			return (0);
		i++;
	}
	return (1);
}

int	contains_invalid_char(char *str, char *valid)
{
	int	i;
	int	j;
	int	found;

	i = 0;
	if (!str || blank_line(str))
		return (1);
	while (str[i] != '\0')
	{
		found = 0;
		j = 0;
		while (valid[j] != '\0')
		{
			if (str[i] == valid[j])
			{
				found = 1;
				break ;
			}
			j++;
		}
		if (!found)
			return (1);
		i++;
	}
	return (0);
}

int	parse_color_component(const char *s, int *i, int *colons)
{
	int	value;
	int	readed_chars;

	readed_chars = 0;
	while (s[(*i) + readed_chars] && s[(*i) + readed_chars] != '\n'
		&& s[(*i) + readed_chars] != ','
		&& s[(*i) + readed_chars] != '\r')
	{
		if (!ft_isdigit(s[(*i) + readed_chars]))
			return (-1);
		readed_chars++;
	}
	if (readed_chars == 0)
		return (-1);
	value = ft_atoi(&s[*i]);
	if (value < 0 || value > 255)
		return (-1);
	while (s[*i] && s[*i] != ',')
		(*i)++;
	if (s[*i] == ',' && s[*i + 1])
	{
		(*i)++;
		(*colons)++;
	}
	return (value);
}

void	save_color_in(const char *s, int *buf, int *count)
{
	int	i;
	int	r;
	int	g;
	int	b;
	int	colons;

	i = 0;
	colons = 0;
	while (ft_isspace(s[i]))
		i++;
	r = parse_color_component(s, &i, &colons);
	g = parse_color_component(s, &i, &colons);
	b = parse_color_component(s, &i, &colons);
	if (r == -1 || g == -1 || b == -1 || colons != 2)
	{
		*buf = -1;
		return ;
	}
	*buf = (r << 16) | (g << 8) | b;
	*count += i - 1;
}

void	save_texture_in(char *s, char **buf, int *count)
{
	int	i;
	int	j;

	i = 0;
	if (!s || !buf)
		return ;
	while (ft_isspace(s[i]))
		i++;
	j = ft_strlen(s + i) - 1;
	while (j >= 0 && ft_isspace(s[i + j]))
		j--;
	if (*buf != NULL)
		free(*buf);
	*buf = ft_strndup(s + i, j + 1);
	*count += i + j + 1;
}

char	*make_padding(size_t count)
{
	char	*padding;
	size_t	i;

	padding = NULL;
	i = 0;
	padding = malloc(count + 1);
	if (!padding)
		return (NULL);
	while (i < count)
	{
		padding[i] = ' ';
		i++;
	}
	padding[i] = '\0';
	return (padding);
}

char	*join_and_replace(char *line, char *padding)
{
	char	*result;
	size_t	len;
	size_t	pad_len;

	result = NULL;
	len = ft_strlen(line);
	pad_len = ft_strlen(padding);
	result = malloc(len + pad_len + 1);
	if (!result)
	{
		free(line);
		free(padding);
		return (NULL);
	}
	ft_strcpy(result, line);
	ft_strcat(result, padding);
	free(line);
	free(padding);
	return (result);
}
static void	remove_newline_and_truncate(char **row)
{
	size_t	len;

	len = ft_strlen(*row);
	if (len > 0 && (*row)[len - 1] == '\n')
		(*row)[len - 1] = '\0';
}

static void	pad_row_with_zeros(char **row, size_t columns)
{
	size_t	len;
	size_t	l;
	char	*zero_buf;
	char	*tmp;
	size_t	i;

	i = -1;
	len = ft_strlen(*row);
	if (len < columns)
	{
		l = columns - len;
		zero_buf = malloc(l + 1);
		if (!zero_buf)
			exit(EXIT_FAILURE);
		while (++i < l)
			zero_buf[i] = 'o';
		zero_buf[l] = '\0';
		tmp = *row;
		*row = ft_strjoin(tmp, zero_buf);
		free(tmp);
		free(zero_buf);
		if (!*row)
			exit(EXIT_FAILURE);
	}
}

static void	add_newline_end(char **row)
{
	size_t	newlen;
	char	*newline_buf;

	newlen = ft_strlen(*row);
	newline_buf = malloc(newlen + 2);
	if (!newline_buf)
		exit(EXIT_FAILURE);
	ft_strcpy(newline_buf, *row);
	newline_buf[newlen] = '\n';
	newline_buf[newlen + 1] = '\0';
	free(*row);
	*row = newline_buf;
}

void	squarify_map(size_t size, t_map *map)
{
	size_t	j;

	j = 0;
	while (j < size)
	{
		remove_newline_and_truncate(&map->map[j]);
		pad_row_with_zeros(&map->map[j], map->columns);
		add_newline_end(&map->map[j]);
		j++;
	}
}

void	check_internal_lines(char *line, t_map *map, size_t columns, size_t ln)
{
	size_t	i;

	(void)columns;
	i = 0;
	while (line[i])
	{
		if (line[i] == 'N' || line[i] == 'S' || line[i] == 'E'
			|| line[i] == 'W')
		{
			map->num_p++;
			map->p_x = i + 0.5;
			map->p_y = (ln - 1) + 0.5;
			init_looking_direction(map, line[i]);
		}
		i++;
	}
}