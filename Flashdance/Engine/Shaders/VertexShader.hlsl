



row_major float4x4 wvp : register(b0);


struct VS_OUTPUT
{
	float4 pos : SV_Position; //For Rasterizer
	float3 worldPos : WORLDPOS; //For Math use
};

VS_OUTPUT main( float3 pos : POSITION )
{
	VS_OUTPUT o;
	o.worldPos = pos; //TODO: not yet compatible with model matrices
	
	float4 pos4 = float4(pos, 1.0f); //Expand Base Vertex to 4 DIM
	o.pos = mul(pos4, wvp); //Where each vertex lands after WVP Transforms (View) - for rasterizer

	return o;
}