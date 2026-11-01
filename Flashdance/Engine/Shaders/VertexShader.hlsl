
//SV_POSITION relays screen coords of pixel in PIXEL COORDINATES ( SCREEN COORDINATES )


float4 main( float3 pos : POSITION ) : SV_POSITION
{
	return float4(pos.x, pos.y, pos.z, 1.0f);

	
	
	
}