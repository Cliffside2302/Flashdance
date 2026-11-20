



row_major float4x4 wvp : register(b0);

float4 main( float3 pos : POSITION ) : SV_POSITION
{
	
	float4 worldPosition = float4(pos, 1.0f);
	
	return mul(worldPosition, wvp);
	
}