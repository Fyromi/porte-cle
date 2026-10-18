#include "view.h"
#include "favorites.h"
#include "inputs.h"

void view_build(struct ui_view *view)
{
	*view = (struct ui_view){
		.fav = favorites_current(),
		.connected = inputs_link_ready(),
	};
}
