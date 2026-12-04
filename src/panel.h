// The File > Git > Panel window and the actions reachable from the menu.
#pragma once

#include <string>

namespace panel
{

// Registers the panel with REAPER screensets (call once after the API loads).
void registerHost();
// Unregisters screensets and destroys the panel (call on unload).
void unregisterHost();

// Command id used for toolbar toggle refresh (from plugin_register("command_id")).
void setActionCommand(int commandId);

// Creates the panel if needed and brings it to front.
void open();

// Opens the panel when closed, closes it when open (toolbar / action toggle).
void toggle();

bool isOpen();
void close();

// Ask REAPER to refresh toolbar/menu toggle state for the panel action.
void refreshToolbarState();

// Re-reads remotes/repositories from the settings and the repository state.
void refresh();

// Cheap poll (called from a REAPER timer): refreshes the panel when the open
// project changed.
void pollProjectChange();

// Status line at the bottom of the panel.
void setStatus(const std::string &message);

} // namespace panel
