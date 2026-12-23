/*
 * SPDX-FileCopyrightText: 2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Turns the list made by server/build_tree.php into the tree of the network.
 */

/** Icon of an item, from its class and, for a probe, from its kind. */
function nodeTreeIcon(item) {
	var kind = String(item.attr("name") || "");

	if (item.is('[class*="port_name"]')) {
		if (item.hasClass("port_nameV") || kind.indexOf("video") === 0)
			return "fa-video-camera";
		return kind.indexOf("output") === 0 ? "fa-cogs" : "fa-plug";
	}
	if (item.hasClass("server"))
		return "fa-database";
	if (item.hasClass("aggregator"))
		return "fa-cubes";
	return item.hasClass("nodeV") ? "fa-video-camera" : "fa-cube";
}

function nodeTreeSetup(tree) {
	var buttons = $(".node-tree-toolbar");
	var branches = tree.find("ul ul");

	function enable(name, on) {
		buttons.find("." + name + " > button").toggleClass("disabled", !on);
	}

	/** Only the actions that make sense for the selected item can be used. */
	function refreshButtons() {
		var item = tree.find("li.li_selected");
		var probe = item.is('[class*="port_name"]');
		enable("view", item.length === 1);
		enable("edit", item.length === 1 && !probe);
		enable("remove", item.length === 1 && !probe);
		enable("addRules", item.hasClass("node") || item.hasClass("aggregator"));
	}

	function askToDelete() {
		var item = tree.find("li.li_selected");
		if (item.length !== 1 || $(this).hasClass("disabled") || !confirm("Delete this node?"))
			return;
		$.post("server/dbOperations.php", {id: item.attr("id").split(" ")[0], type: "delete"})
			.done(function () {
				item.remove();
				refreshButtons();
			})
			.fail(function (answer) {
				alert(answer.responseText || "The node was not deleted");
			});
	}

	tree.find("li").each(function () {
		var item = $(this);
		var label = item.contents().filter(function () { return this.nodeType === 3; });
		var text = $.trim(label.text());
		label.remove();
		item.prepend($("<span>").append($("<i>").addClass("fa " + nodeTreeIcon(item)),
			$("<a>").attr({href: "#", title: "Select"}).text(text)));
	});

	tree.on("click", "li > span > a", function (event) {
		var item = $(this).closest("li");
		var select = !item.hasClass("li_selected");
		event.preventDefault();
		tree.find("li.li_selected").removeClass("li_selected");
		item.toggleClass("li_selected", select);
		refreshButtons();
	});

	// the tree is created again at every update: the old handlers must go
	buttons.off(".nodeTree")
		.on("click.nodeTree", ".remove > button", askToDelete)
		.on("click.nodeTree", ".expandAll > button", function () { branches.show(); })
		.on("click.nodeTree", ".collapseAll > button", function () { branches.hide(); });
	refreshButtons();
}
