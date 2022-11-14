
/* File for 'narrow_bridge' task implementation.  
   SPbSTU, IBKS, 2017 */

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "narrow-bridge.h"

int normal_l, doctor_l, normal_r, doctor_r, on_bridge;
unsigned int doctor_all;

int mark_dir, mark_doc, mark_norm;
int in_way;
struct semaphore normal_left, doctor_left, normal_right, doctor_right /*lock*/;
int first, first_d;

// Called before test. Can initialize some synchronization objects.
void narrow_bridge_init(unsigned num_emergency_left, unsigned num_emergency_right)
{
	sema_init(&normal_left, 0);
	sema_init(&doctor_left, 0);
	sema_init(&normal_right, 0);
	sema_init(&doctor_right, 0);

	normal_l = 0;
	doctor_l = 0;
	normal_r = 0;
	doctor_r = 0;

	on_bridge = 0;
	in_way = 0;

	mark_dir = 0;
	mark_doc = 0;
	mark_norm = 0;

	first = 1;
	first_d = 1;

	doctor_all = num_emergency_left + num_emergency_right;
}

void arrive_bridge(enum car_priority prio UNUSED, enum car_direction dir UNUSED)
{
	if (doctor_all != 0){
		if (prio == car_emergency){
			if (dir == dir_left){
				if (first_d!=1){
					doctor_l++;
					sema_down(&doctor_left);
				}
				else{
					first = 0;
					first_d = 0;
				}
			}
			else if (dir == dir_right){
				if (first_d!=1){
					doctor_r++;
					sema_down(&doctor_right);
				}
				else{
					first = 0;
					first_d = 0;
				}
			}
		}
		else if (prio == car_normal){
			if (dir == dir_left){
				normal_l++;			
				sema_down(&normal_left);
			}
			else if (dir == dir_right){
				normal_r++;
				sema_down(&normal_right);
			}
		}
	}
	else {		
		if (prio == car_normal){
			if (dir == dir_left){
				if (first!=1){
					normal_l++;
					sema_down(&normal_left);
				}
				else{
					first = 0;
				}
			}
			else if (dir == dir_right){
				if (first!=1){
					normal_r++;
					sema_down(&normal_right);
				}
				else{
					first = 0;
				}
			}
		}
	}
}

void exit_bridge(enum car_priority prio UNUSED, enum car_direction dir UNUSED)
{
	mark_doc = 0;
	mark_norm = 0;
	if (on_bridge > 0){
		on_bridge--;
	}
	if (on_bridge == 0){
		mark_dir = 0;
	}
	if (mark_dir == 0){
		
		if(doctor_l >= 2 ){
			
			mark_dir = 1;
			doctor_l = doctor_l - 2;
			mark_doc = 3;
			mark_norm = 0;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if (doctor_r >= 2){
			mark_dir = 2;
			doctor_r = doctor_r - 2;
			mark_doc = 3;
			mark_norm = 0;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if ((doctor_l == 1) && (normal_l != 0)){
			mark_dir = 1;
			doctor_l--;
			normal_l--;
			mark_doc = 1;
			mark_norm = 2;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if ((doctor_r == 1) && (normal_r != 0)){
			mark_dir = 2;
			doctor_r--;
			normal_r--;
			mark_doc = 1;
			mark_norm = 2;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if (doctor_l == 1){
			mark_dir = 1;
			doctor_l--;
			mark_doc = 1;
			mark_norm = 0;
			on_bridge++;
			in_way = 1;
		}
		else if (doctor_r == 1){
			mark_dir = 2;
			doctor_r--;
			mark_doc = 1;
			mark_norm = 0;
			on_bridge++;
			in_way = 1;
		}
		else if (normal_l >= 2){
			mark_dir = 1;
			normal_l = normal_l - 2;
			mark_norm = 3;
			mark_doc = 0;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if (normal_r >= 2){
			mark_dir = 2;
			normal_r = normal_r - 2;
			mark_norm = 3;
			mark_doc = 0;
			on_bridge = on_bridge + 2;
			in_way = 2;
		}
		else if (normal_l == 1){
			mark_dir = 1;
			normal_l--;
			mark_norm = 1;
			mark_doc = 0;
			on_bridge++;
			in_way = 1;
		}
		else if (normal_r == 1){
			mark_dir = 2;
			normal_r--;
			mark_norm = 1;
			mark_doc = 0;
			on_bridge++;
			in_way = 1;
		}
		else {
			return;
		}
	}
	else if (mark_dir == 1){
		if (doctor_l >= 1){
			doctor_l--;
			mark_doc = 1;
			mark_norm = 0;
			on_bridge++;
			in_way = 1;
		}
		else if (doctor_r >= 1){
			return;
		}
		else if (normal_l >= 1){
			normal_l--;
			mark_norm = 1;
			mark_doc = 0;
			on_bridge++;
			in_way = 1;
		}
		else {
			return;
		}
	}
	else if (mark_dir == 2){
		if (doctor_r >= 1){
			doctor_r--;
			mark_doc = 1;
			mark_norm = 0;
			on_bridge++;
			in_way = 1;
		}
		else if (doctor_l >= 1){
			return;
		}
		else if (normal_r >= 1){
			normal_r--;
			mark_norm = 1;
			mark_doc = 0;
			on_bridge++;
			in_way = 1;
		}
		else {
			return;
		}
	}


	if (in_way == 2){
		if ((mark_doc == 3) && (mark_dir == 1)){
			sema_up(&doctor_left);
			sema_up(&doctor_left);
		}
		else if ((mark_doc == 3) && (mark_dir == 2)){
			sema_up(&doctor_right);
			sema_up(&doctor_right);
		}
		else if ((mark_norm == 3) && (mark_dir == 2)){
			sema_up(&normal_right);
			sema_up(&normal_right);
		}
		else if ((mark_norm == 3) && (mark_dir == 1)){
			sema_up(&normal_left);
			sema_up(&normal_left);
		}
		else if ((mark_doc == 1) && (mark_norm ==2) && (mark_dir == 1)){
			sema_up(&doctor_left);
			sema_up(&normal_left);
		}
		else if ((mark_doc == 1) && (mark_norm ==2) && (mark_dir == 2)){
			sema_up(&doctor_right);
			sema_up(&normal_right);
		}
	}
	else if (in_way == 1){
		if ((mark_doc == 1) && (mark_norm == 0) && (mark_dir == 2)){
			sema_up(&doctor_right);
		}
		else if ((mark_doc == 1) && (mark_norm == 0) && (mark_dir == 1)){
			sema_up(&doctor_left);
		}
		else if ((mark_norm == 1) && (mark_doc == 0) && (mark_dir == 1)){
			sema_up(&normal_left);
		}
		else if ((mark_norm == 1) && (mark_doc == 0) && (mark_dir == 2)){
			sema_up(&normal_right);
		}
	}
	else {
		return;
	}
}
