#include "version.hpp"
#include "polygon_generator.hpp"

#define _(STRING) gettext(STRING)

namespace po = boost::program_options;

enum ExitCode
{
    SUCCESS = 0,
    FAILURE = 1
};
ExitCode exit_code = SUCCESS;

inline std::istream &operator >> ( std::istream &in, PolygonGenerator::PolygonType &type )
{
    std::string arg;
    in >> arg;

    if ( arg == "convex-rejection-sampling" )
        type = PolygonGenerator::PolygonType::CONVEX_REJECTION_SAMPLING;
    else if ( arg == "convex-circle-sampling" )
        type = PolygonGenerator::PolygonType::CONVEX_CIRCLE_SAMPLING;
    else if ( arg == "concave-circle-sampling-one-point" )
        type = PolygonGenerator::PolygonType::CONCAVE_CIRCLE_SAMPLING_ONE_POINT;
    else if ( arg == "concave-circle-sampling-more-than-one-point" )
        type = PolygonGenerator::PolygonType::CONCAVE_CIRCLE_SAMPLING_MORE_THAN_ONE_POINT;
    else
    {
        //throw po::validation_error(po::validation_error::invalid_option_value);
        std::ostringstream ss;
        ss << _( "Value must be \"convex-rejection-sampling\" or \"convex-circle-sampling\" or \"concave-circle-sampling-one-point\" or \"concave-circle-sampling-more-than-one-point\" you supplied " )
           << std::quoted(
               arg );
        throw std::invalid_argument( ss.str() );
    }

    return in;
}

inline std::istream &operator >> ( std::istream &in, PolygonGenerator::RandomGeneratorType &type )
{
    std::string arg;
    in >> arg;

    if ( arg == "mt19937" )
        type = PolygonGenerator::RandomGeneratorType::MT19937;
    else if ( arg == "mt19937_64" )
        type = PolygonGenerator::RandomGeneratorType::MT19937_64;
    else if ( arg == "xs16" )
        type = PolygonGenerator::RandomGeneratorType::XOR_SHIFT_16;
    else if ( arg == "xs32" )
        type = PolygonGenerator::RandomGeneratorType::XOR_SHIFT_32;
    else if ( arg == "xs64" )
        type = PolygonGenerator::RandomGeneratorType::XOR_SHIFT_64;
    else if ( arg == "xs1024" )
        type = PolygonGenerator::RandomGeneratorType::XOR_SHIFT_1024;
    else if ( arg == "rand16" )
        type = PolygonGenerator::RandomGeneratorType::RAND16;
    else if ( arg == "rand32" )
        type = PolygonGenerator::RandomGeneratorType::RAND32;
    else if ( arg == "rand64" )
        type = PolygonGenerator::RandomGeneratorType::RAND64;
    else
    {
        //throw po::validation_error(po::validation_error::invalid_option_value);
        std::ostringstream ss;
        ss << _( "Value must be \"mt19937\" or \"mt19937_64\" or \"xs16\" or \"xs32\" or \"xs64\" or \"xs1024\" or \"rand16\" or \"rand32\" or \"rand64\" you supplied " )
           << std::quoted( arg );
        throw std::invalid_argument( ss.str() );
    }

    return in;
}

int main( int argc, char **argv )
{
    // gettext
    setlocale( LC_ALL, "" );
    bindtextdomain( "lang", "./locales/" );
    bind_textdomain_codeset( "lang", "UTF-8" );
    textdomain( "lang" );

    // Общие опции
    po::options_description options( _( "Options" ) );
    options.add_options()
    ( "help,h", _( "Get help message" ) )
    ( "version,V", _( "Get program version" ) )
    ( "verbose,v", _( "Enable verbose program output" ) )

    ( "number-of-vertices,n", po::value<unsigned int>()->default_value( 5 ), _( "Required number of polygon vertices" ) )
    ( "polygon-type", po::value <PolygonGenerator::PolygonType> ()
      ->value_name( "convex-rejection-sampling|convex-circle-sampling|concave-circle-sampling-one-point|concave-circle-sampling-more-than-one-point" )
      ->default_value( PolygonGenerator::PolygonType::CONVEX_REJECTION_SAMPLING, "convex-rejection-sampling" ),
      _( "The type of polygon to be generated" ) )
    ( "random-generator-type", po::value<PolygonGenerator::RandomGeneratorType>()
      ->value_name( "mt19937|mt19937_64|xs16|xs32|xs64|xs1024|rand16|rand32|rand64" )
      ->default_value( PolygonGenerator::RandomGeneratorType::MT19937, "mt19937" ),
      _( "Random number generator to be used" ) )

    ( "coordinate-generation-range-min", po::value<double>()->default_value( 0 ),
      _( "Lower bound for the range of generated vertex coordinates" ) )
    ( "coordinate-generation-range-max", po::value<double>()->default_value( 20 ),
      _( "Upper bound for the range of generated vertex coordinates" ) )

    ( "file,f", po::value<std::string>(),
      _( "The name of the file in Wavefront (.obj) format where the polygon will be saved" ) )
    ;

    po::options_description desc;
    desc.add( options );

    try
    {
        po::variables_map vm;
        po::store( po::command_line_parser( argc, argv ).options( desc ).allow_unregistered().run(), vm );
        po::notify( vm );

        // Вывод help
        if ( vm.count( "help" ) )
        {
            std::cout << desc << '\n';
            return exit_code;
        }

        // Вывод версии
        if ( vm.count( "version" ) )
        {
            std::string version = "?";

            #if defined(__VERSION_H__)
            version = std::to_string( VERSION_MAJOR ) + "."
                      + std::to_string( VERSION_MINOR ) + "."
                      + std::to_string( VERSION_PATCH ) + "."
                      + std::to_string( VERSION_TWEAK ) + "-"
                      + BUILD_DATE;

            #if defined(__GIT_VERSION_H__)
            version += " (" + std::string( GIT_COMMIT_HASH ) + ")";
            #endif

            #endif

            std::cout << version << std::endl;
            return exit_code;
        }

        // Get program configuration
        unsigned int number_of_vertices = vm["number-of-vertices"].as<unsigned int>();

        PolygonGenerator::PolygonType polygon_type = vm["polygon-type"].as<PolygonGenerator::PolygonType>();
        PolygonGenerator::RandomGeneratorType random_generator_type =
            vm["random-generator-type"].as<PolygonGenerator::RandomGeneratorType>();

        double coordinate_generation_range_min = vm["coordinate-generation-range-min"].as<double>(),
               coordinate_generation_range_max = vm["coordinate-generation-range-max"].as<double>();

        if ( !vm.count( "file" ) )
            throw std::runtime_error( _( "You didn't specify an output file" ) );

        std::string filename = vm["file"].as<std::string>();

        // Start generation
        PolygonGenerator polygon_generator( number_of_vertices, polygon_type, random_generator_type,
                                            coordinate_generation_range_min, coordinate_generation_range_max );
        PolygonGenerator::Polygon polygon = polygon_generator.generate_polygon();

        // Output
        std::ostringstream out;

        for ( const PolygonGenerator::Point2D &p : polygon )
            out << "v " << p.x << " " << p.y << " 0" << std::endl;

        // Output the face in OBJ format
        out << "l";

        for ( size_t i = 1; i <= polygon.size(); i++ )
            out << " " << i;

        out << " 1";

        out << std::endl;

        // Open a file in output mode
        std::ofstream outfile;
        outfile.open( filename, std::ios::out );

        if ( !outfile.good() )
            throw std::runtime_error( _( "Cannot open file: " ) + filename );

        #ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4996)
        #endif

        std::locale utf8_locale( std::locale(), new std::codecvt_utf8<char> );
        outfile.imbue( utf8_locale );

        #ifdef _MSC_VER
#pragma warning(pop)
        #endif

        outfile << out.str();
        outfile.close();

        if ( vm.count( "verbose" ) )
            std::cout << out.str();
    }
    catch ( const po::error &ex )
    {
        std::cerr << ex.what() << std::endl;
        exit_code = FAILURE;
    }
    catch ( const std::invalid_argument &ex )
    {
        std::cerr << ex.what() << std::endl;
        exit_code = FAILURE;
    }
    catch ( const PolygonGenerator::RuntimeError &ex )
    {
        std::cerr << ex.what() << std::endl;
        exit_code = FAILURE;
    }
    catch ( const std::runtime_error &ex )
    {
        std::cerr << ex.what() << std::endl;
        exit_code = FAILURE;
    }

    return exit_code;
}