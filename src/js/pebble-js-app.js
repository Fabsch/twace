Pebble.addEventListener('ready', function(e)
{
	console.log("Ready blub");
});

Pebble.addEventListener('appmessage', function(e)
{

});


Pebble.addEventListener('showConfiguration', function(e)
{
	Pebble.openURL('...');
});
Pebble.addEventListener('webviewclosed', function(e)
{
	console.log("Stuff received from config: " + e.response);
});
