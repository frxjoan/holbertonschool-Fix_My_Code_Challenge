#include "lists.h"
#include <stdlib.h>

/**
 * delete_dnodeint_at_index - Delete a node at a specific index from a list
 *
 * @head: A pointer to the first element of a list
 * @index: The index of the node to delete
 *
 * Return: 1 on success, -1 on failure
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *current;
	dlistint_t *previous;
	unsigned int i;

	/* Reject empty lists before touching any node. */
	if (head == NULL || *head == NULL)
	{
		return (-1);
	}

	current = *head;
	/* Deleting the first node must move head and clear the new prev link. */
	if (index == 0)
	{
		*head = current->next;
		if (*head != NULL)
		{
			(*head)->prev = NULL;
		}
		free(current);
		return (1);
	}

	for (i = 0; current != NULL && i < index; i++)
	{
		current = current->next;
	}
	if (current == NULL)
	{
		return (-1);
	}

	/* Reconnect both neighbors before freeing the removed node. */
	previous = current->prev;
	previous->next = current->next;
	if (current->next != NULL)
	{
		/* Keep the next node linked back to the previous one. */
		current->next->prev = previous;
	}
	free(current);
	return (1);
}