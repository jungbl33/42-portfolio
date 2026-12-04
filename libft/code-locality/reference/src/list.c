#include "libft.h"
#include <stdlib.h>

t_list *ft_lstnew(void *content)
{
    t_list *node = malloc(sizeof(*node));
    if (!node)
        return NULL;
    node->content = content;
    node->next = NULL;
    return node;
}

void ft_lstadd_front(t_list **lst, t_list *new)
{
    new->next = *lst;
    *lst = new;
}

int ft_lstsize(t_list *lst)
{
    int count = 0;

    while (lst) {
        count++;
        lst = lst->next;
    }
    return count;
}

t_list *ft_lstlast(t_list *lst)
{
    if (!lst)
        return NULL;
    while (lst->next)
        lst = lst->next;
    return lst;
}

void ft_lstadd_back(t_list **lst, t_list *new)
{
    if (!*lst)
        *lst = new;
    else
        ft_lstlast(*lst)->next = new;
}

void ft_lstdelone(t_list *lst, void (*del)(void *))
{
    if (!lst)
        return;
    del(lst->content);
    free(lst);
}

void ft_lstclear(t_list **lst, void (*del)(void *))
{
    while (*lst) {
        t_list *next = (*lst)->next;
        ft_lstdelone(*lst, del);
        *lst = next;
    }
}

void ft_lstiter(t_list *lst, void (*f)(void *))
{
    while (lst) {
        f(lst->content);
        lst = lst->next;
    }
}

t_list *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
    t_list *head = NULL;
    t_list **tail = &head;

    while (lst) {
        void *mapped = f(lst->content);
        t_list *node = ft_lstnew(mapped);
        if (!node) {
            del(mapped);
            ft_lstclear(&head, del);
            return NULL;
        }
        *tail = node;
        tail = &node->next;
        lst = lst->next;
    }
    return head;
}
