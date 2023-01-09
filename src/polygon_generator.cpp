// precompiled
#include "stable.hpp"

// other include
#include "polygon_generator.hpp"

#define _(STRING) gettext(STRING)

void PolygonGenerator::fill_vector_with_random_values( std::vector<double> &v )
{
    size_t size = _number_of_vertices;

    switch ( _random_generator_type )
    {
        case MT19937:
            while ( size-- )
                v.push_back( _coordinate_generation_range( _mt ) );

            return;

        case MT19937_64:
            while ( size-- )
                v.push_back( _coordinate_generation_range( _mt64 ) );

            return;
    }

    // работа с указателем, реализация скрыта от пользователя
    double *random_buffer = new double[size];

    if (random_buffer == nullptr)
        throw RuntimeError( _( "Cannot create *random_buffer dynamic array" ) );
        //throw std::runtime_error( _("Cannot create *random_buffer dynamic array") );

    int ret = 0;

    switch ( _random_generator_type )
    {
        case XOR_SHIFT_16:
            ret = fill_buffer_xs16( &_rctx16, random_buffer, size );
            break;

        case XOR_SHIFT_32:
            ret = fill_buffer_xs32( &_rctx32, random_buffer, size );
            break;

        case XOR_SHIFT_64:
            ret = fill_buffer_xs64( &_rctx64, random_buffer, size );
            break;

        case XOR_SHIFT_1024:
            ret = fill_buffer_xs1024( &_rctx1024, random_buffer, size );
            break;

        case RAND16:
            ret = fill_buffer_rand16( &_rctx16, random_buffer, size );
            break;

        case RAND32:
            ret = fill_buffer_rand32( &_rctx32, random_buffer, size );
            break;

        case RAND64:
            ret = fill_buffer_rand64( &_rctx64, random_buffer, size );
            break;
    }

    if ( ret != 0 )
        throw RuntimeError( _( "Something error in fill_buffer function" ) );
        //throw std::runtime_error(_("Something error in fill_buffer function"));

    // сместить в заданный диапазон
    for ( double *ptr = random_buffer, *end = random_buffer + size; ptr != end; ptr++ )
        *ptr = _coordinate_generation_range_min + *ptr * ( _coordinate_generation_range_max -
                                                           _coordinate_generation_range_min );

    v = { random_buffer, random_buffer + size };

    delete[] random_buffer;
}

PolygonGenerator::Polygon &PolygonGenerator::generate_polygon()
{
    // Generate two lists of random X and Y coordinates
    std::vector<double> xPool;
    std::vector<double> yPool;

    fill_vector_with_random_values( xPool );
    fill_vector_with_random_values( yPool );

    // Sort them
    std::sort( xPool.begin(), xPool.end() );
    std::sort( yPool.begin(), yPool.end() );

    // Isolate the extreme points
    double minX = xPool[0];
    double maxX = xPool[_number_of_vertices - 1];
    double minY = yPool[0];
    double maxY = yPool[_number_of_vertices - 1];

    // Divide the interior points into two chains & Extract the vector components
    std::vector<double> xVec;
    std::vector<double> yVec;

    double lastTop = minX, lastBot = minX;

    for ( unsigned int i = 1; i < _number_of_vertices - 1; i++ )
    {
        double x = xPool[i];

        if ( _boolean( _mt ) )
        {
            xVec.push_back( x - lastTop );
            lastTop = x;
        }
        else
        {
            xVec.push_back( lastBot - x );
            lastBot = x;
        }
    }

    xVec.push_back( maxX - lastTop );
    xVec.push_back( lastBot - maxX );

    double lastLeft = minY, lastRight = minY;

    for ( unsigned int i = 1; i < _number_of_vertices - 1; i++ )
    {
        double y = yPool[i];

        if ( _boolean( _mt ) )
        {
            yVec.push_back( y - lastLeft );
            lastLeft = y;
        }
        else
        {
            yVec.push_back( lastRight - y );
            lastRight = y;
        }
    }

    yVec.push_back( maxY - lastLeft );
    yVec.push_back( lastRight - maxY );

    // Randomly pair up the X - and Y - components
    std::shuffle( yVec.begin(), yVec.end(), _mt );

    // Combine the paired up components into vectors
    std::vector<Point2D> vec;

    for ( unsigned int i = 0; i < _number_of_vertices; i++ )
    {
        Point2D p = { xVec[i], yVec[i] };
        vec.push_back( p );
    }

    // Sort the vectors by angle
    std::sort( vec.begin(), vec.end(), []( const Point2D & A, const Point2D & B )
    {
        return std::atan2( A.y, A.x ) < std::atan2( B.y, B.x );
    } );

    // Lay them end-to-end
    double x = 0, y = 0;
    double minPolygonX = 0;
    double minPolygonY = 0;

    static std::vector<Point2D> result;

    for ( unsigned int i = 0; i < _number_of_vertices; i++ )
    {
        Point2D p = { x, y };
        result.push_back( p );

        x += vec[i].x;
        y += vec[i].y;

        minPolygonX = ( minPolygonX < x ) ? minPolygonX : x;
        minPolygonY = ( minPolygonY < y ) ? minPolygonY : y;
    }

    // Move the polygon to the original min and max coordinates
    double xShift = minX - minPolygonX;
    double yShift = minY - minPolygonY;

    for ( unsigned int i = 0; i < _number_of_vertices; i++ )
    {
        Point2D p = result[i];
        p.x += xShift;
        p.y += yShift;

        result[i] = p;
    }

    return result;
}
