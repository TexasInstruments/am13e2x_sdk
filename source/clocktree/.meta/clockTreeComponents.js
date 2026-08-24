var device = system.deviceData.device

if (device == "AM13E230x")
{
	exports = system.getScript("/clocktree/.meta/am13e230x/clockTreeComponents.js");
}

if (device == "AM13E232x")
{
	exports = system.getScript("/clocktree/.meta/am13e232x/clockTreeComponents.js");
}
