//=============================================================================
// avl.c - AVL-tree based on binary search tree (bst.h/bst.c)
//=============================================================================
#include "avl.h"
#define DEBUG 0
//=============================================================================
// local prototypes
//-----------------------------------------------------------------------------
static AVL srr(AVL T);
static AVL slr(AVL T);
static AVL drr(AVL T);
static AVL dlr(AVL T);
//=============================================================================
// Public functions, exported via .h-file
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// avl_add: adds the value val to AVL T in a balanced fashion
//-----------------------------------------------------------------------------
AVL avl_add(AVL T, int val)
{
	if(DEBUG)printf("avl_add (%d)\n",val);
	
	T = bst_add(T, val);
	T = balance(T);

	return T;
}
//-----------------------------------------------------------------------------
// avl_rem: removes the value val from AVL T in a balanced fashion
//-----------------------------------------------------------------------------
AVL avl_rem(AVL T, int val)
{
	if(DEBUG)printf("avl_rem (%d)\n",val);
	
	T = bst_rem(T, val);
	T = balance(T);

	return T;
}
//-----------------------------------------------------------------------------
// balance: balances the AVL tree T if needed
//-----------------------------------------------------------------------------
AVL balance(AVL T)
{
	if(!T) return NULL;

	int bf = height(get_LC(T)) - height(get_RC(T));

	if (bf > 1)
	{
		if (height(get_LC(get_LC(T))) >= height(get_RC(get_LC(T))))
			return srr(T);

		else
			return drr(T);
	}

	if(bf < -1)
	{
		if (height(get_RC(get_RC(T))) >= height(get_LC(get_RC(T))))
			return slr(T);

		else 
			return dlr(T);
	}
	return (T);
}
//=============================================================================
// Private functions, for local use only
//-----------------------------------------------------------------------------
static AVL srr(AVL T)
{
	if(DEBUG)printf("srr\n");
	
	AVL L = get_LC(T);
	AVL LR = get_RC(L);

	T = set_LC(T,LR);
	L = set_RC(L,T);

	return L;
}
static AVL slr(AVL T)
{
	if(DEBUG)printf("slr\n");
	AVL R = get_RC(T);
	AVL RL = get_LC(R);

	T = set_RC(T, RL);
	R = set_LC(R, T);

	return R;
}
static AVL drr(AVL T)
{
	if(DEBUG)printf("drr\n");

	AVL left_sub = get_LC(T);
	left_sub = slr(left_sub);
	T = set_LC(T, left_sub);
	
	return srr(T);
}
static AVL dlr(AVL T)
{
	if(DEBUG)printf("drr\n");

	AVL right_sub = get_RC(T);
	right_sub = srr(right_sub);
	T = set_RC(T, right_sub);

	return slr(T);
}
