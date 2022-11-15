
/* File for 'narrow_bridge' task implementation.
   SPbSTU, IBKS, 2017 */

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "narrow-bridge.h"

int on_bridge, on_dir, is_first;
int car_left, car_right, doc_left, doc_right;
struct semaphore s_car_left, s_doc_left, s_car_right, s_doc_right /*lock*/;

/*
enum car_priority
{
   car_normal = 0,   // Low priority car
   car_emergency = 1 // High priority car
};

enum car_direction
{
   dir_left = 0, // Going from left -> right
   dir_right = 1 // Going from right -> left
};
*/

// Called before test. Can initialize some synchronization objects.
void narrow_bridge_init(void)
{
	sema_init(&s_car_left, 0);
	sema_init(&s_doc_left, 0);
	sema_init(&s_car_right, 0);
	sema_init(&s_doc_right, 0);

	car_left = 0;
	car_right = 0;
	doc_left = 0;
	doc_right = 0;

	on_bridge = 0;
	on_dir = 0;
	is_first = 1;
}

void arrive_bridge(enum car_priority prio, enum car_direction dir)
{
	int i = 4 * is_first + prio * 2 + dir;
	switch (i)
	{
	case 0:
		car_left++;
		sema_down(&s_car_left);
		break;
	case 1:
		car_right++;
		sema_down(&s_car_right);
		break;
	case 2:
		doc_left++;
		sema_down(&s_doc_left);
		break;
	case 3:
		doc_right++;
		sema_down(&s_doc_right);
		break;
	case 4:
		is_first = 0;
		on_bridge = 1;
		on_dir = dir;
		break;
	case 5:
		is_first = 0;
		on_bridge = 1;
		on_dir = dir;
		break;
	case 6:
		is_first = 0;
		on_bridge = 1;
		on_dir = dir;
		break;
	case 7:
		is_first = 0;
		on_bridge = 1;
		on_dir = dir;
		break;

	default:
		break;
	}
}

void exit_bridge(enum car_priority prio UNUSED, enum car_direction dir UNUSED)
{
	// printf("!+Stats:\ncurrent: prio: %d, dir %d\ncl:%d, cr:%d\ndl:%d, dr:%d\non_br:%d, on_dr:%d\n", prio, dir, car_left, car_right, doc_left, doc_right, on_bridge, on_dir);

	on_bridge--;
	if (on_dir == dir_left)
	{
		// Сейчас едем слева направо
		if (doc_left > 1)
		{
			// Слева больше одной скорой ждут очереди
			if (on_bridge < 2)
			{
				// на мосту есть место
				doc_left--;
				sema_up(&s_doc_left);
				on_bridge++;
				if (on_bridge < 2)
				{
					// На мосту осталось еще место
					doc_left--;
					sema_up(&s_doc_left);
					on_bridge++;
				}
			}
		}
		else
		{
			// Слева либо нет скорых, либо 1 (особый случай)
			if (on_bridge == 0 && doc_right > 1)
			{
				// Справа больше одной скорой ждут очереди, а мост пуст
				doc_right--;
				sema_up(&s_doc_right);
				on_dir = dir_right;
				on_bridge++;
				if (on_bridge < 2)
				{
					// На мосту осталось еще место
					doc_right--;
					sema_up(&s_doc_right);
					on_bridge++;
				}
				// Скорые сменили направление на справа
			}
			else if (doc_left == 1)
			{
				// Слева осталась ровно одна скорая
				if (on_bridge == 1)
				{
					// На мосту кто-то остался
					doc_left--;
					sema_up(&s_doc_left);
					on_bridge++;
				}
				else if (on_bridge == 0)
				{
					// Мост пустой
					doc_left--;
					sema_up(&s_doc_left);
					on_bridge++;
					if (car_left > 0)
					{
						// Можем пустить машинки слева
						car_left--;
						sema_up(&s_car_left);
						on_bridge++;
					}
				}
			}
			else
			{
				// Слева нет скорых, смотрим справа
				if (doc_right == 1)
				{
					// Справа осталась ровно одна скорая
					if (on_bridge == 0)
					{
						on_dir = dir_right;
						// На мосту кто-то остался
						doc_right--;
						sema_up(&s_doc_right);
						on_bridge++;
						if (car_right > 0)
						{
							// Можем пустить машинки слева
							car_right--;
							sema_up(&s_car_right);
							on_bridge++;
						}
					}
				}
				else
				{
					// Скорых не осталось
					// Пускаем машинки
					if (car_left > 0 && on_bridge == 1)
					{
						// На мосту кто-то есть, а слева есть машинки
						car_left--;
						sema_up(&s_car_left);
						on_bridge++;
					}
					else if (car_left > 0 && on_bridge == 0)
					{
						// Мост пустой, а слева есть машинки
						car_left--;
						sema_up(&s_car_left);
						on_bridge++;
						if (car_left)
						{
							car_left--;
							sema_up(&s_car_left);
							on_bridge++;
						}
					}
					else if (car_left == 0 && car_right > 0 && on_bridge == 0)
					{
						// Мост пустой, слева нет машинок, смотрим справа
						on_dir = dir_right;
						car_right--;
						sema_up(&s_car_right);
						on_bridge++;
						if (car_right)
						{
							car_right--;
							sema_up(&s_car_right);
							on_bridge++;
						}
					}
				}
			}
		}
	}
	else if (on_dir == dir_right)
	{
		// Сейчас едем справа налево
		if (doc_right > 1)
		{
			// Слева больше одной скорой ждут очереди
			if (on_bridge < 2)
			{
				// на мосту есть место
				doc_right--;
				sema_up(&s_doc_right);
				on_bridge++;
				if (on_bridge < 2)
				{
					// На мосту осталось еще место
					doc_right--;
					sema_up(&s_doc_right);
					on_bridge++;
				}
			}
		}
		else
		{
			// Справа либо нет скорых, либо 1 (особый случай)
			if (on_bridge == 0 && doc_left > 1)
			{
				// Слева больше одной скорой ждут очереди, а мост пуст
				doc_left--;
				sema_up(&s_doc_left);
				on_dir = dir_left;
				on_bridge++;
				if (on_bridge < 2)
				{
					// На мосту осталось еще место
					doc_left--;
					sema_up(&s_doc_left);
					on_bridge++;
				}
				// Скорые сменили направление на слева
			}
			else if (doc_right == 1)
			{
				// Справа осталась ровно одна скорая
				if (on_bridge == 1)
				{
					// На мосту кто-то остался
					doc_right--;
					sema_up(&s_doc_right);
					on_bridge++;
				}
				else if (on_bridge == 0)
				{
					// Мост пустой
					doc_right--;
					sema_up(&s_doc_right);
					on_bridge++;
					if (car_right > 0)
					{
						// Можем пустить машинки справа
						car_right--;
						sema_up(&s_car_right);
						on_bridge++;
					}
				}
			}
			else
			{
				// Справа нет скорых, смотрим Слева
				if (doc_left == 1)
				{
					// Слева осталась ровно одна скорая
					if (on_bridge == 0)
					{
						on_dir = dir_left;
						// На мосту никого нет
						doc_left--;
						sema_up(&s_doc_left);
						on_bridge++;
						if (car_left > 0)
						{
							// Можем пустить машинки справа
							car_left--;
							sema_up(&s_car_left);
							on_bridge++;
						}
					}
				}
				else
				{
					// Скорых не осталось
					// Пускаем машинки
					if (car_right > 0 && on_bridge == 1)
					{
						// На мосту кто-то есть, а справа есть машинки
						car_right--;
						sema_up(&s_car_right);
						on_bridge++;
					}
					else if (car_right > 0 && on_bridge == 0)
					{
						// Мост пустой, а справа есть машинки
						car_right--;
						sema_up(&s_car_right);
						on_bridge++;
						if (car_right)
						{
							car_right--;
							sema_up(&s_car_right);
							on_bridge++;
						}
					}
					else if (car_right == 0 && car_left > 0 && on_bridge == 0)
					{
						// Мост пустой, справа нет машинок, смотрим слева
						on_dir = dir_left;
						car_left--;
						sema_up(&s_car_left);
						on_bridge++;
						if (car_left)
						{
							car_left--;
							sema_up(&s_car_left);
							on_bridge++;
						}
					}
				}
			}
		}
	}
	// if (on_dir == dir_left)
	// {
	// 	if (doc_left > 0 && on_bridge == 1)
	// 	{
	// 		doc_left--;
	// 		sema_up(&s_doc_left);
	// 		on_bridge++;
	// 	}
	// 	else if (doc_left > 0 && on_bridge == 0)
	// 	{
	// 		doc_left--;
	// 		sema_up(&s_doc_left);
	// 		on_bridge++;
	// 		if (doc_left)
	// 		{
	// 			doc_left--;
	// 			sema_up(&s_doc_left);
	// 			on_bridge++;
	// 		}
	// 	}
	// 	else if (doc_left == 0 && doc_right > 0 && on_bridge == 0)
	// 	{
	// 		on_dir = dir_right;
	// 		doc_right--;
	// 		sema_up(&s_doc_right);
	// 		on_bridge++;
	// 		if (doc_right)
	// 		{
	// 			doc_right--;
	// 			sema_up(&s_doc_right);
	// 			on_bridge++;
	// 		}
	// 	}
	// 	else if (doc_left == 0 && doc_right == 0) // нет скорых
	// 	{
	// 		if (car_left > 0 && on_bridge == 1)
	// 		{
	// 			car_left--;
	// 			sema_up(&s_car_left);
	// 			on_bridge++;
	// 		}
	// 		else if (car_left > 0 && on_bridge == 0)
	// 		{
	// 			car_left--;
	// 			sema_up(&s_car_left);
	// 			on_bridge++;
	// 			if (car_left)
	// 			{
	// 				car_left--;
	// 				sema_up(&s_car_left);
	// 				on_bridge++;
	// 			}
	// 		}
	// 		else if (car_left == 0 && car_right > 0 && on_bridge == 0)
	// 		{
	// 			on_dir = dir_right;
	// 			car_right--;
	// 			sema_up(&s_car_right);
	// 			on_bridge++;
	// 			if (car_right)
	// 			{
	// 				car_right--;
	// 				sema_up(&s_car_right);
	// 				on_bridge++;
	// 			}
	// 		}
	// 		else if (car_left == 0 && car_right > 0 && on_bridge == 1)
	// 		{
	// 			car_right--;
	// 			sema_up(&s_car_right);
	// 			on_bridge++;
	// 		}
	// 	}
	// }
	// else
	// {
	// 	if (doc_right > 0 && on_bridge == 1)
	// 	{
	// 		doc_right--;
	// 		sema_up(&s_doc_right);
	// 		on_bridge++;
	// 	}
	// 	else if (doc_right > 0 && on_bridge == 0)
	// 	{
	// 		doc_right--;
	// 		sema_up(&s_doc_right);
	// 		on_bridge++;
	// 		if (doc_right)
	// 		{
	// 			doc_right--;
	// 			sema_up(&s_doc_right);
	// 			on_bridge++;
	// 		}
	// 	}
	// 	else if (doc_right == 0 && doc_left && on_bridge == 0)
	// 	{
	// 		doc_left--;
	// 		on_dir = dir_left;
	// 		sema_up(&s_doc_left);
	// 		on_bridge++;
	// 		if (doc_left)
	// 		{
	// 			doc_left--;
	// 			sema_up(&s_doc_left);
	// 			on_bridge++;
	// 		}
	// 	}
	// 	else if (doc_left == 0 && doc_right == 0) // нет скорых
	// 	{
	// 		if (car_right > 0 && on_bridge == 1)
	// 		{
	// 			car_right--;
	// 			sema_up(&s_car_right);
	// 			on_bridge++;
	// 		}
	// 		if (car_right > 0 && on_bridge == 0)
	// 		{
	// 			car_right--;
	// 			sema_up(&s_car_right);
	// 			on_bridge++;
	// 			if (car_right)
	// 			{
	// 				car_right--;
	// 				sema_up(&s_car_right);
	// 				on_bridge++;
	// 			}
	// 		}
	// 		else if (car_right == 0 && car_left > 0 && on_bridge == 0)
	// 		{
	// 			on_dir = dir_left;
	// 			car_left--;
	// 			sema_up(&s_car_left);
	// 			on_bridge++;
	// 			if (car_left)
	// 			{
	// 				car_left--;
	// 				sema_up(&s_car_left);
	// 				on_bridge++;
	// 			}
	// 		}
	// 		else if (car_right == 0 && car_left > 0 && on_bridge == 1)
	// 		{
	// 			car_left--;
	// 			sema_up(&s_car_left);
	// 			on_bridge++;
	// 		}
	// 	}
	// }
	// printf("?=Stats:\ncurrent: prio: %d, dir %d\ncl:%d, cr:%d\ndl:%d, dr:%d\non_br:%d, on_dr:%d\n", prio, dir, car_left, car_right, doc_left, doc_right, on_bridge, on_dir);
}
