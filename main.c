/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niaandri <niaandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/06 19:22:28 by niaandri          #+#    #+#             */
/*   Updated: 2026/03/06 19:24:32 by niaandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_vector  vect_add(t_vector a, t_vector b)
{
	t_vector	res;

	res.x = a.x + b.x;
	res.y = a.y + b.y;
	res.z = a.z + b.z;
	return (res);
}

t_vector  vect_sub(t_vector a, t_vector b)
{
	t_vector	res;

	res.x = a.x - b.x;
	res.y = a.y - b.y;
	res.z = a.z - b.z;
	return (res);
}
t_vector vect_scale(t_vector a, double n)
{
	t_vector res;

	res.x = a.x * n;
	res.y = a.y * n;
	res.z = a.z * n;
	return (res);
}

double  vect_len(t_vector a)
{
	double	res;

	res = sqrt((a.x * a.x) + (a.y * a.y) + (a.z * a.z));
	return (res);
}

double  vect_dot(t_vector a, t_vector b)
{
	double	res;

	res = (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
	return (res);
}

t_vector vect_norm(t_vector a)
{
	double	len;
	t_vector res;

	len = vect_len(a);
	if (len == 1e-9)
		return(a);

	res.x = (a.x / len);
	res.y = (a.y / len);
	res.z = (a.z / len);
	return (res);
}

t_vector vect_cross(t_vector a, t_vector b)
{
	t_vector res;

	res.x = (a.y * b.z - a.z * b.y);
	res.y = (a.z * b.x - a.x * b.z);
	res.z = (a.x * b.y - a.y * b.x);
	return (res);
}
t_ray create_ray(t_mlx mlx, int px, int py, t_camera cam)
{
	t_ray ray;
	double u;
	double v;
	double scale;
	t_vector right;
	t_vector up;

	v = ((double)py / mlx.height) * 2.0 - 1.0;
	u = ((double)px / mlx.width) * 2.0 - 1.0;
	ray.origin = cam.origin;
	scale = tan(((double)cam.fov / 2)* PI / 180.0);
	u = u * scale;
	v = v * scale;
	right = vect_cross(cam.direction, (t_vector){0, 1, 0});
	up = vect_cross(right, cam.direction);
	ray.direction =  vect_add(vect_add(
		vect_scale(vect_cross(cam.direction, (t_vector){0, 1, 0}), u), 
		vect_scale(vect_cross(right, cam.direction), v)), cam.direction);
	ray.direction = vect_norm(ray.direction);
	return (ray);
}

bool inter_sphere(t_ray ray, t_sphere sphere, t_hit *hit)
{
    t_vector oc;
    double a;
    double b;
    double c;
    double discriminant;

	oc = vect_sub(ray.origin, sphere.center);
	a = vect_dot(ray.direction, ray.direction);
	b = 2.0 * vect_dot(oc, ray.direction);
	c = vect_dot(oc, oc) - (sphere.radius * sphere.radius);
	discriminant = (b * b) - (4 * a * c);
	if (discriminant < 0)
		return (false);
	else
	{
		double t = (-b - sqrt(discriminant)) / (2.0 * a);
		if (t < 0)
			t = (-b + sqrt(discriminant)) / (2.0 * a);
		if (t < 0)
			return (false);
		hit->t = t;
		hit->point = vect_add(ray.origin, vect_scale(ray.direction, t));
		hit->normal = vect_norm(vect_sub(hit->point, sphere.center));
		hit->color = sphere.color;
		return (true);
	}
}
/* fabs  = valeur absolue */
bool inter_plane(t_ray ray, t_plane plane, t_hit *hit)
{

    double res;
	double t;

	res = vect_dot(plane.normal, ray.direction);
	if (fabs(res) < 1e-9)
		return (false);
	t = vect_dot(plane.normal, vect_sub(plane.point, ray.origin)) / res;
	if (t < 0)
		return (false);
	hit->t = t;
	hit->point = vect_add(ray.origin, vect_scale(ray.direction, t));
	hit->normal = plane.normal;
	hit->color = plane.color;
	return (true);
}