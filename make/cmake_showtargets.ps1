#
# In windows, this script is invoked by the make target "showtargets"
# to output the supported cmake build targets
#

param(
	[string]$buildPath
)

$outputString = cmake --build $buildPath --target help;
$outputString = $outputString | Select-String -Pattern '\.elf|\.a'
$outputString = $outputString | ForEach-Object {
			$target = ($_.ToString() -Split ':')[0].Trim();
			if ($target) {
				"cmake --build $buildPath --target $target";
			}
		};
$outputString
