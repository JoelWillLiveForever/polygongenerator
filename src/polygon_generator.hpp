#pragma once

class PolygonGenerator
{
    public:
        // Тип данных для хранения вершин многоугольника
        typedef struct
        {
            double x;
            double y;
        } Point2D;

        // Тип данных для хранения многоугольника
        typedef std::vector<Point2D> Polygon;

        // Тип данных для выбора типа многоугольника: выпуклый или вогнутый
        typedef enum
        {
            CONVEX_REJECTION_SAMPLING,
            CONVEX_CIRCLE_SAMPLING,
            CONCAVE_CIRCLE_SAMPLING_ONE_POINT,
            CONCAVE_CIRCLE_SAMPLING_MORE_THAN_ONE_POINT
        } PolygonType;

        typedef enum
        {
            MT19937,
            MT19937_64,
            XOR_SHIFT_16,
            XOR_SHIFT_32,
            XOR_SHIFT_64,
            XOR_SHIFT_1024,
            RAND16,
            RAND32,
            RAND64,
        } RandomGeneratorType;

        class RuntimeError : public std::exception
        {
            private:
                std::string _message;

            public:
                RuntimeError( const std::string &message ) :
                    _message( message )
                {}

                const char *what() const noexcept override
                {
                    return _message.c_str();
                }
        };

    private:
        unsigned int _number_of_vertices;
        PolygonType _polygon_type;
        RandomGeneratorType _random_generator_type;

        // Random generators fields
        double _coordinate_generation_range_min;
        double _coordinate_generation_range_max;

        std::uniform_real_distribution<double> _coordinate_generation_range;
        std::uniform_real_distribution<double> _angle_generation_range;
        std::uniform_int_distribution<int> _boolean;

        std::random_device _rd;

        std::mt19937 _mt;
        std::mt19937_64 _mt64;

        RandomContext16 _rctx16;
        RandomContext32 _rctx32;
        RandomContext64 _rctx64;
        RandomContext1024 _rctx1024;

        //void init_random_generators();
        void fill_vector_with_random_values( std::vector<double> &v, bool is_angles );

    public:
        PolygonGenerator( unsigned int number_of_vertices, PolygonType polygon_type, RandomGeneratorType random_generator_type,
                          double coordinate_generation_range_min, double coordinate_generation_range_max ) :
            _coordinate_generation_range_min( coordinate_generation_range_min ),
            _coordinate_generation_range_max( coordinate_generation_range_max ),
            _coordinate_generation_range( coordinate_generation_range_min, coordinate_generation_range_max ),
            _angle_generation_range( 0.0, 360.0 ), _boolean( 0, 1 ),
            _mt( _rd() ), _mt64( _rd() ),
            _number_of_vertices( number_of_vertices ), _polygon_type( polygon_type ),
            _random_generator_type( random_generator_type )
        {
            InitRandomContext16( &_rctx16 );
            InitRandomContext32( &_rctx32 );
            InitRandomContext64( &_rctx64 );
            InitRandomContext1024( &_rctx1024 );
        };

        void set_number_of_vertices( unsigned int number_of_vertices )
        {
            _number_of_vertices = number_of_vertices;
        }
        unsigned int get_number_of_vertices()
        {
            return _number_of_vertices;
        }

        void set_polygon_type( PolygonType polygon_type )
        {
            _polygon_type = polygon_type;
        }
        PolygonType get_polygon_type()
        {
            return _polygon_type;
        }

        void set_random_generator_type( RandomGeneratorType random_generator_type )
        {
            _random_generator_type = random_generator_type;
        }
        RandomGeneratorType get_random_generator_type()
        {
            return _random_generator_type;
        }

        Polygon &generate_polygon();

    private:
        void convex_rejection_sampling( Polygon &polygon );
        void convex_circle_sampling( Polygon &polygon );

        void concave_circle_sampling_one_point( Polygon &polygon );
        void concave_circle_sampling_more_than_one_point( Polygon &polygon );
};