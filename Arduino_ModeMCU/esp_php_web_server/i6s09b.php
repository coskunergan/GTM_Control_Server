<?php 

$netip = '0.0.0.0';
$netip = $_SERVER['REMOTE_ADDR'];
$clientDetails = json_decode(file_get_contents("http://ipinfo.io/$netip/json"));
$path = "i6s09b/". $netip;

if(file_exists($$path))
{
  	print('Please Wait.');
   	$file = fopen ($path , 'r') or die ("File Not Open!"); 
   	$str = fread($file, filesize($path));
  	parse_str($str);
  	if(empty($ip))
    {
  		print('Device not ready!');
    }
  	else
  	{
		header("Location: http://" . $ip, true, 301);
		exit();
 	}
}
else
{
	print('Device not exist!');
}

?>